#pragma once
// =============================================================
//  MajoranaLab :: core/kinematics/PlaneMotion.hpp
//
//  Analytical solutions for the classic cases of planar motion.
//  These functions return exact values — no numerical integration.
//
//  Cases covered:
//    1. Uniform Rectilinear Motion (URM)
//    2. Uniformly Accelerated Motion (UAM)
//    3. Projectile Motion
//    4. Uniform Circular Motion (UCM)
//    5. Uniformly Accelerated Circular Motion (UACM)
// =============================================================

#include "../math/Vector2.hpp"
#include "Particle.hpp"
#include <cmath>
#include <numbers>  // std::numbers::pi (C++20)

namespace majorana {

// =============================================================
//  1. UNIFORM RECTILINEAR MOTION (URM)
//     a = 0  →  v = const  →  r(t) = r₀ + v₀·t
// =============================================================
namespace urm {

    // Position at time t
    inline Vec2 position(Vec2 r0, Vec2 v0, double t) {
        return r0 + v0 * t;
    }

    // Time to reach a given x coordinate (vx ≠ 0)
    inline double timeToReachX(double x0, double vx, double x_target) {
        return (x_target - x0) / vx;
    }

} // namespace urm


// =============================================================
//  2. UNIFORMLY ACCELERATED MOTION (UAM)
//     a = const
//     v(t) = v₀ + a·t
//     r(t) = r₀ + v₀·t + ½·a·t²
//     v²   = v₀² + 2·a·(r - r₀)   [component-wise]
// =============================================================
namespace uam {

    // Velocity at time t
    inline Vec2 velocity(Vec2 v0, Vec2 a, double t) {
        return v0 + a * t;
    }

    // Position at time t
    inline Vec2 position(Vec2 r0, Vec2 v0, Vec2 a, double t) {
        return r0 + v0 * t + a * (0.5 * t * t);
    }

    // Speed squared from displacement (scalar, along one axis)
    //   v² = v₀² + 2·a·Δx
    inline double speedSquared(double v0, double a, double dx) {
        return v0 * v0 + 2.0 * a * dx;
    }

    // Time to reach a given speed (scalar, along one axis)
    //   t = (v - v₀) / a
    inline double timeToSpeed(double v0, double a, double v_target) {
        return (v_target - v0) / a;
    }

} // namespace uam


// =============================================================
//  3. PROJECTILE MOTION
//
//  Launch from r₀ = (x₀, y₀) with speed v₀ at angle θ.
//  Horizontal: uniform (aₓ = 0)
//  Vertical:   free fall (aᵧ = -g)
//
//  x(t) = x₀ + v₀·cos(θ)·t
//  y(t) = y₀ + v₀·sin(θ)·t - ½·g·t²
//  vx   = v₀·cos(θ)        (constant)
//  vy   = v₀·sin(θ) - g·t
//
//  Range (y₀ = 0):  R = v₀²·sin(2θ) / g
//  Max height:      H = v₀²·sin²(θ) / (2g)
//  Flight time:     T = 2·v₀·sin(θ) / g
//  Max range angle: θ = 45°
// =============================================================
namespace projectile {

    constexpr double G = 9.81; // m/s²

    // Position at time t
    inline Vec2 position(Vec2 r0, double v0, double theta, double t,
                         double g = G) {
        double vx = v0 * std::cos(theta);
        double vy = v0 * std::sin(theta);
        return {
            r0.x + vx * t,
            r0.y + vy * t - 0.5 * g * t * t
        };
    }

    // Velocity at time t
    inline Vec2 velocity(double v0, double theta, double t,
                         double g = G) {
        return {
            v0 * std::cos(theta),
            v0 * std::sin(theta) - g * t
        };
    }

    // Total flight time (landing at same height y₀)
    //   T = 2·v₀·sin(θ) / g
    inline double flightTime(double v0, double theta, double g = G) {
        return 2.0 * v0 * std::sin(theta) / g;
    }

    // Horizontal range (landing at same height y₀)
    //   R = v₀²·sin(2θ) / g
    inline double range(double v0, double theta, double g = G) {
        return v0 * v0 * std::sin(2.0 * theta) / g;
    }

    // Maximum height above launch point
    //   H = v₀²·sin²(θ) / (2g)
    inline double maxHeight(double v0, double theta, double g = G) {
        double sinT = std::sin(theta);
        return v0 * v0 * sinT * sinT / (2.0 * g);
    }

    // Angle for maximum range (θ = π/4 = 45°)
    inline double optimalAngle() {
        return std::numbers::pi / 4.0;
    }

    // Build a Particle ready for projectile simulation
    inline Particle makeParticle(Vec2 r0, double v0, double theta,
                                 double mass = 1.0, double g = G) {
        return Particle(
            mass,
            r0,
            { v0 * std::cos(theta), v0 * std::sin(theta) },
            { 0.0, -g }
        );
    }

} // namespace projectile


// =============================================================
//  4. UNIFORM CIRCULAR MOTION (UCM)
//
//  Particle moves on a circle of radius R at constant speed.
//  Angular velocity ω = const, angle θ(t) = θ₀ + ω·t
//
//  r(t) = R·(cos(θ), sin(θ))
//  v(t) = R·ω·(-sin(θ), cos(θ))   |v| = R·ω = const
//  a(t) = -ω²·r(t)                 centripetal, toward center
//  |a|  = ω²·R = v²/R
//
//  Period:    T = 2π / ω
//  Frequency: f = ω / 2π  [Hz]
// =============================================================
namespace ucm {

    // Position at time t (center at origin)
    inline Vec2 position(double R, double omega, double theta0, double t) {
        double theta = theta0 + omega * t;
        return { R * std::cos(theta), R * std::sin(theta) };
    }

    // Velocity at time t
    inline Vec2 velocity(double R, double omega, double theta0, double t) {
        double theta = theta0 + omega * t;
        return { -R * omega * std::sin(theta),
                  R * omega * std::cos(theta) };
    }

    // Centripetal acceleration at time t (points toward center)
    inline Vec2 acceleration(double R, double omega, double theta0, double t) {
        Vec2 r = position(R, omega, theta0, t);
        return r * (-omega * omega);
    }

    // Speed from radius and angular velocity
    inline double speed(double R, double omega) { return R * omega; }

    // Centripetal acceleration magnitude: aₙ = v²/R = ω²·R
    inline double centripetalAcc(double R, double omega) {
        return omega * omega * R;
    }

    // Period: T = 2π / ω
    inline double period(double omega) {
        return 2.0 * std::numbers::pi / omega;
    }

    // Frequency: f = ω / 2π
    inline double frequency(double omega) {
        return omega / (2.0 * std::numbers::pi);
    }

    // Angular velocity from period
    inline double omegaFromPeriod(double T) {
        return 2.0 * std::numbers::pi / T;
    }

} // namespace ucm


// =============================================================
//  5. UNIFORMLY ACCELERATED CIRCULAR MOTION (UACM)
//
//  Angular acceleration α = const
//  ω(t)  = ω₀ + α·t
//  θ(t)  = θ₀ + ω₀·t + ½·α·t²
//  aₜ    = R·α     (tangential, changes speed)
//  aₙ    = ω²·R    (centripetal, changes direction)
//  |a|   = sqrt(aₜ² + aₙ²)
// =============================================================
namespace uacm {

    // Angular velocity at time t
    inline double omega(double omega0, double alpha, double t) {
        return omega0 + alpha * t;
    }

    // Angle at time t
    inline double theta(double theta0, double omega0, double alpha, double t) {
        return theta0 + omega0 * t + 0.5 * alpha * t * t;
    }

    // Position at time t (center at origin)
    inline Vec2 position(double R, double theta0, double omega0,
                         double alpha, double t) {
        double th = theta(theta0, omega0, alpha, t);
        return { R * std::cos(th), R * std::sin(th) };
    }

    // Tangential acceleration magnitude: aₜ = R·α
    inline double tangentialAcc(double R, double alpha) {
        return R * alpha;
    }

    // Total acceleration magnitude: |a| = sqrt(aₜ² + aₙ²)
    inline double totalAcceleration(double R, double alpha, double omega_t) {
        double at = R * alpha;
        double an = omega_t * omega_t * R;
        return std::sqrt(at * at + an * an);
    }

} // namespace uacm

} // namespace majorana