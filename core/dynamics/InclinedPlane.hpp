#pragma once
// =============================================================
//  MajoranaLab :: core/dynamics/InclinedPlane.hpp
//
//  Complete analysis of motion on an inclined plane.
//
//  The inclined plane is the archetypal dynamics problem:
//  it combines Newton's laws, weight decomposition, normal force,
//  and friction in a single clean setup.
//
//  Convention:
//    - θ (theta): angle of inclination from horizontal [rad]
//    - x-axis: along the slope (positive = downhill)
//    - y-axis: perpendicular to slope (positive = away from surface)
//    - All scalar functions return positive = downhill direction
//
//  Cases:
//    1. Frictionless incline         (μ = 0)
//    2. With kinetic friction        (body sliding)
//    3. With static friction         (body at rest or on verge)
//    4. Body pushed uphill
// =============================================================

#include "../math/Vector2.hpp"
#include "Force.hpp"
#include "Weight.hpp"
#include "Friction.hpp"
#include <cmath>
#include <limits>
#include <stdexcept>
#include <vector>

namespace majorana {
namespace incline {

// =============================================================
//  COMPLETE STATE OF A BODY ON AN INCLINE
// =============================================================
struct InclineState {
    double mass;        // kg
    double theta;       // rad — angle of inclination
    double g;           // m/s² — gravitational acceleration
    double mu_s;        // static friction coefficient
    double mu_k;        // kinetic friction coefficient
    bool   sliding;     // true if currently in motion downhill
};

// =============================================================
//  FORCE COMPONENTS
// =============================================================

// Weight component along slope (downhill = positive)
//   Fd = m·g·sin(θ)
inline double drivingForce(double mass, double theta,
                            double g = gravity::G_EARTH) {
    return mass * g * std::sin(theta);
}

// Normal force magnitude
//   N = m·g·cos(θ)
inline double normalForce(double mass, double theta,
                           double g = gravity::G_EARTH) {
    return mass * g * std::cos(theta);
}

// Kinetic friction force magnitude (opposing downhill motion)
//   fk = μk · N = μk · m·g·cos(θ)
inline double kineticFrictionForce(double mass, double theta,
                                    double mu_k,
                                    double g = gravity::G_EARTH) {
    return mu_k * normalForce(mass, theta, g);
}

// Maximum static friction magnitude
//   fs_max = μs · N = μs · m·g·cos(θ)
inline double maxStaticFriction(double mass, double theta,
                                 double mu_s,
                                 double g = gravity::G_EARTH) {
    return mu_s * normalForce(mass, theta, g);
}

// =============================================================
//  EQUILIBRIUM CHECK
//
//  A body on a slope is in equilibrium (at rest) if:
//    m·g·sin(θ) ≤ μs · m·g·cos(θ)
//    i.e.  tan(θ) ≤ μs
// =============================================================
inline bool isInEquilibrium(double theta, double mu_s) {
    return !friction::willSlide(theta, mu_s);
}

// =============================================================
//  ACCELERATION
//
//  Case 1: Frictionless (μ = 0)
//    a = g·sin(θ)
//
//  Case 2: Kinetic friction, sliding DOWN
//    a = g·(sin(θ) - μk·cos(θ))
//
//  Case 3: Kinetic friction, pushed UP (friction now aids gravity)
//    a = g·(sin(θ) + μk·cos(θ))   [deceleration uphill]
//
//  a > 0 → accelerates downhill
//  a < 0 → decelerates (would decelerate on the way up)
//  a = 0 → constant velocity (or at rest)
// =============================================================

// Acceleration sliding DOWN the slope
inline double accelerationDown(double g, double theta,
                                double mu_k = 0.0) {
    if (!(g >= 0 && std::isfinite(g) && mu_k >= 0 && std::isfinite(mu_k)
          && theta >= 0 && theta <= std::numbers::pi / 2))
        throw std::domain_error("Invalid incline parameters");
    return g * (std::sin(theta) - mu_k * std::cos(theta));
}

// Acceleration while body moves UP the slope
// (both gravity and friction act downhill / opposing upward motion)
inline double accelerationUp(double g, double theta,
                              double mu_k = 0.0) {
    // Both gravity component AND friction oppose upward motion
    if (!(g >= 0 && std::isfinite(g) && mu_k >= 0 && std::isfinite(mu_k)
          && theta >= 0 && theta <= std::numbers::pi / 2))
        throw std::domain_error("Invalid incline parameters");
    return g * (std::sin(theta) + mu_k * std::cos(theta));
}

// Net force along slope (positive = downhill)
inline double netForceSlopeDown(double mass, double g,
                                 double theta, double mu_k = 0.0) {
    return mass * accelerationDown(g, theta, mu_k);
}

// =============================================================
//  FULL FORCE BREAKDOWN (returns list of Forces)
//
//  World frame: x = horizontal (rightward), y = vertical (upward)
//  Slope rises to the right at angle θ.
// =============================================================
inline std::vector<Force> forceBreakdown(double mass, double theta,
                                          double mu_k = 0.0,
                                          double g = gravity::G_EARTH,
                                          bool sliding = true) {
    std::vector<Force> result;

    // 1. Weight (straight down)
    result.push_back(Force({ 0.0, -mass * g },
                            ForceType::Weight, "W"));

    // 2. Normal force (perpendicular to slope, away from surface)
    double N = mass * g * std::cos(theta);
    // Normal direction in world frame: (-sin θ, cos θ)
    result.push_back(Force(
        { -std::sin(theta) * N, std::cos(theta) * N },
        ForceType::Normal, "N"
    ));

    // 3. Friction (along slope, opposing motion)
    // The static branch assumes the surface can support equilibrium.
    if (!sliding || mu_k > 0.0) {
        double f = sliding ? mu_k * N : drivingForce(mass, theta, g);
        result.push_back(Force(
            { std::cos(theta) * f, std::sin(theta) * f },
            ForceType::Friction, sliding ? "fk" : "fs"
        ));
    }

    return result;
}

// =============================================================
//  ANGLE OF REPOSE  (convenience wrapper)
//   θ_max = arctan(μs)
// =============================================================
inline double angleOfRepose(double mu_s) {
    return friction::angleOfRepose(mu_s);
}

// =============================================================
//  VELOCITY AT BOTTOM of incline (starting from rest)
//
//  Using v² = v₀² + 2·a·d  with v₀=0:
//    v = sqrt(2 · a · d)
//    where d = length of slope, a = accelerationDown(...)
// =============================================================
inline double velocityAtBottom(double slopeLength, double g,
                                double theta, double mu_k = 0.0) {
    if (!(slopeLength >= 0 && std::isfinite(slopeLength)))
        throw std::domain_error("Expected a finite nonnegative distance");
    double a = accelerationDown(g, theta, mu_k);
    if (a <= 0.0) return 0.0;   // won't reach bottom
    return std::sqrt(2.0 * a * slopeLength);
}

// Time to slide down from rest
//   d = ½·a·t²  → t = sqrt(2d/a)
inline double timeToSlideDown(double slopeLength, double g,
                               double theta, double mu_k = 0.0) {
    if (!(slopeLength >= 0 && std::isfinite(slopeLength)))
        throw std::domain_error("Expected a finite nonnegative distance");
    double a = accelerationDown(g, theta, mu_k);
    if (slopeLength == 0) return 0.0;
    if (a <= 0.0) return std::numeric_limits<double>::infinity();
    return std::sqrt(2.0 * slopeLength / a);
}

} // namespace incline
} // namespace majorana
