#pragma once
// =============================================================
//  MajoranaLab :: core/dynamics/Spring.hpp
//
//  Elastic forces — Hooke's Law and spring-mass systems.
//
//  Hooke's Law (1678):
//    F = -k · x
//
//  where:
//    k = spring constant [N/m]  (stiffness)
//    x = displacement from natural length (equilibrium) [m]
//    F = restoring force [N]  (always opposes displacement)
//
//  The minus sign is crucial: the spring always pulls/pushes
//  back toward x = 0 (equilibrium). This is a RESTORING force.
//
//  Elastic potential energy:
//    Ep = ½ · k · x²   [J]
//
//  Spring-mass system undergoes Simple Harmonic Motion (SHM):
//    ω₀ = sqrt(k/m)     [rad/s]
//    T  = 2π/ω₀ = 2π·sqrt(m/k)   [s]
//    f  = 1/T = (1/2π)·sqrt(k/m)  [Hz]
//
//  Note: SHM is introduced here; full derivation (ODE solution)
//  belongs to the Oscillations chapter (Phase III).
// =============================================================

#include "../math/Vector2.hpp"
#include "Force.hpp"
#include <cmath>
#include <numbers>
#include <stdexcept>

namespace majorana {
namespace spring {

// =============================================================
//  HOOKE'S LAW  (1D)
//
//    F = -k · x
//
//  x > 0 (stretched): F < 0 (pulls back toward 0)
//  x < 0 (compressed): F > 0 (pushes back toward 0)
// =============================================================
inline double force1D(double k, double x) {
    return -k * x;
}

// Hooke's Law as a Force (2D, displacement vector from equilibrium)
//   F = -k · Δr
inline Force force2D(double k, Vec2 displacement) {
    return Force(
        displacement * (-k),
        ForceType::Spring,
        "Fspring"
    );
}

// =============================================================
//  ELASTIC POTENTIAL ENERGY
//
//    Ep = ½ · k · x²
//
//  Always non-negative. Maximum at max displacement (amplitude).
//  Zero at equilibrium.
// =============================================================
inline double potentialEnergy(double k, double x) {
    return 0.5 * k * x * x;
}

// Potential energy for 2D displacement
inline double potentialEnergy2D(double k, Vec2 displacement) {
    double x = displacement.magnitude();
    return potentialEnergy(k, x);
}

// =============================================================
//  SPRING ELONGATION FROM APPLIED FORCE
//
//    x = F / k   (static equilibrium: spring force = applied force)
// =============================================================
inline double elongation(double k, double F_applied) {
    if (k <= 0.0)
        throw std::domain_error("spring constant must be positive");
    return F_applied / k;
}

// Elongation of vertical spring hanging a mass m:
//   x_eq = m·g / k   (static equilibrium position below attachment)
inline double staticElongation(double k, double mass,
                                double g = 9.81) {
    if (k <= 0.0)
        throw std::domain_error("spring constant must be positive");
    return mass * g / k;
}

// =============================================================
//  SPRINGS IN SERIES AND PARALLEL
//
//  Series:   1/k_eq = 1/k1 + 1/k2 + ...   (softer)
//  Parallel: k_eq   = k1 + k2 + ...        (stiffer)
// =============================================================
inline double seriesEquivalent(double k1, double k2) {
    if (k1 <= 0.0 || k2 <= 0.0)
        throw std::domain_error("spring constants must be positive");
    return (k1 * k2) / (k1 + k2);
}

inline double parallelEquivalent(double k1, double k2) {
    return k1 + k2;
}

// =============================================================
//  SIMPLE HARMONIC MOTION (SHM)
//
//  Spring-mass system: m·ẍ = -k·x
//  Solution: x(t) = A·cos(ω₀·t + φ₀)
//
//  Angular frequency:  ω₀ = sqrt(k/m)
//  Period:             T  = 2π/ω₀ = 2π·sqrt(m/k)
//  Frequency:          f  = 1/T
//  Amplitude:          A  = max displacement
//
//  Note: T is INDEPENDENT of amplitude (isochronism).
// =============================================================

// Angular frequency of oscillation
inline double angularFrequency(double k, double mass) {
    if (k <= 0.0 || mass <= 0.0)
        throw std::domain_error("k and mass must be positive");
    return std::sqrt(k / mass);
}

// Period of oscillation  T = 2π·sqrt(m/k)
inline double period(double k, double mass) {
    return 2.0 * std::numbers::pi / angularFrequency(k, mass);
}

// Frequency of oscillation
inline double frequency(double k, double mass) {
    return 1.0 / period(k, mass);
}

// Position in SHM at time t:  x(t) = A·cos(ω₀t + φ₀)
inline double position(double A, double omega0,
                        double phi0, double t) {
    return A * std::cos(omega0 * t + phi0);
}

// Velocity in SHM: v(t) = -A·ω₀·sin(ω₀t + φ₀)
inline double velocity(double A, double omega0,
                        double phi0, double t) {
    return -A * omega0 * std::sin(omega0 * t + phi0);
}

// Acceleration in SHM: a(t) = -A·ω₀²·cos(ω₀t + φ₀) = -ω₀²·x(t)
inline double acceleration(double A, double omega0,
                             double phi0, double t) {
    return -A * omega0 * omega0 * std::cos(omega0 * t + phi0);
}

// Maximum speed in SHM:  v_max = A·ω₀
inline double maxSpeed(double A, double omega0) {
    return A * omega0;
}

// Maximum acceleration in SHM:  a_max = A·ω₀²
inline double maxAcceleration(double A, double omega0) {
    return A * omega0 * omega0;
}

// Total mechanical energy in SHM:
//   E = ½·m·v_max² = ½·k·A²
inline double totalEnergy(double k, double A) {
    return 0.5 * k * A * A;
}

} // namespace spring
} // namespace majorana
