#pragma once
// =============================================================
//  MajoranaLab :: core/dynamics/Weight.hpp
//
//  Gravitational weight and normal force.
//
//  Weight is the gravitational force acting on a body near the
//  surface of a planet. It is NOT the same as mass — weight
//  depends on the gravitational field g.
//
//    W = m · g     [N]   (vector, pointing downward)
//
//  The normal force N is the contact force a surface exerts
//  on a body perpendicular to the surface.
//  On a flat horizontal surface: N = W = m·g (upward).
// =============================================================

#include "../math/Vector2.hpp"
#include "Force.hpp"
#include <stdexcept>
#include <cmath>
#include <algorithm>
#include <numbers>

namespace majorana {
namespace gravity {

// Default gravitational accelerations [m/s²]
// (same presets as UAM demo for consistency)
constexpr double G_EARTH   =  9.81;
constexpr double G_MOON    =  1.62;
constexpr double G_MARS    =  3.71;
constexpr double G_JUPITER = 24.79;
constexpr double G_SATURN  = 10.44;
constexpr double G_SUN     = 274.0;

// =============================================================
//  WEIGHT
//
//    W = m · g   (downward, i.e. in the -y direction)
//
//  Returns weight as a Force (with type = Weight).
// =============================================================
inline Force weight(double mass, double g = G_EARTH) {
    if (!(mass >= 0 && g >= 0 && std::isfinite(mass) && std::isfinite(g)))
        throw std::domain_error("Expected finite nonnegative mass and gravity");
    return Force({ 0.0, -mass * g }, ForceType::Weight, "W");
}

// Weight magnitude only (scalar)
inline double weightMagnitude(double mass, double g = G_EARTH) {
    return -weight(mass, g).vector.y;
}

// =============================================================
//  NORMAL FORCE — HORIZONTAL SURFACE
//
//  On a flat horizontal surface with no vertical acceleration:
//    N = m·g   (upward, +y direction)
//
//  If the body accelerates vertically (elevator):
//    N = m·(g + ay)
//      ay > 0  → N > mg  (accelerating upward, feels heavier)
//      ay < 0  → N < mg  (accelerating downward, feels lighter)
//      ay = -g → N = 0   (free fall: weightlessness)
// =============================================================
inline Force normalForceFlat(double mass, double g = G_EARTH,
                              double ay = 0.0) {
    if (!std::isfinite(ay)) throw std::domain_error("Invalid elevator acceleration");
    // Contact is unilateral. A faster downward acceleration separates the floor.
    double N = std::max(0.0, weightMagnitude(mass, g) + mass * ay);
    return Force({ 0.0, N }, ForceType::Normal, "N");
}

// Apparent weight (magnitude of normal force) in an elevator
inline double apparentWeight(double mass, double ay,
                             double g = G_EARTH) {
    return normalForceFlat(mass, g, ay).vector.y;
}

// =============================================================
//  NORMAL FORCE — INCLINED PLANE
//
//  For a body on a plane inclined at angle θ from horizontal:
//
//    Weight components:
//      W_parallel = m·g·sin(θ)    (along the plane, downhill)
//      W_perp     = m·g·cos(θ)    (into the surface)
//
//    Normal force (perpendicular to surface, no ay):
//      N = m·g·cos(θ)
//
//  θ in radians.
// =============================================================
inline Force normalForceInclined(double mass, double theta,
                                  double g = G_EARTH) {
    if (theta < 0.0 || theta > std::numbers::pi / 2.0)
        throw std::domain_error("theta must be in [0, pi/2]");
    double N = mass * g * std::cos(theta);
    // Normal force direction: perpendicular to inclined surface
    // In 2D (x = along slope horizontal projection, y = up):
    // The normal points: (-sin θ, cos θ) away from surface
    return Force({ -std::sin(theta) * N, std::cos(theta) * N },
                 ForceType::Normal, "N");
}

// Normal force magnitude on inclined plane
inline double normalForceMagnitude(double mass, double theta,
                                    double g = G_EARTH) {
    return mass * g * std::cos(theta);
}

// Weight component along the inclined plane (downhill)
inline double weightParallelComponent(double mass, double theta,
                                       double g = G_EARTH) {
    return mass * g * std::sin(theta);
}

// Weight component perpendicular to inclined plane (into surface)
inline double weightPerpComponent(double mass, double theta,
                                   double g = G_EARTH) {
    return mass * g * std::cos(theta);
}

} // namespace gravity
} // namespace majorana
