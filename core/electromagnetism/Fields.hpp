#pragma once
#include "../math/Vector2.hpp"
#include <cmath>
#include <numbers>
#include <stdexcept>

namespace majorana::em {
// Vacuum constants in SI. The magnetic permeability follows from the wave speed.
inline constexpr double pi = std::numbers::pi;
inline constexpr double c = 299792458;
inline constexpr double epsilon0 = 8.8541878128e-12;
inline constexpr double mu0 = 1 / (epsilon0 * c * c);
inline constexpr double k = 1 / (4 * pi * epsilon0);

inline double distance(Vec2 r) {
    double d = std::hypot(r.x, r.y);
    if (!(d > 0 && std::isfinite(d)))
        throw std::domain_error("Field requires a finite nonzero separation");
    return d;
}
// r points from source to observer. Positive current points out of the plane.
inline Vec2 electricField(double charge, Vec2 r) {
    double d = distance(r);
    return r * (k * charge / (d * d * d));
}
inline double potential(double charge, Vec2 r) { return k * charge / distance(r); }
inline Vec2 wireField(double current, Vec2 r) {
    double d = distance(r);
    return Vec2{-r.y, r.x} * (mu0 * current / (2 * pi * d * d));
}
inline double electricFlux(double enclosedCharge) { return enclosedCharge / epsilon0; }
inline double inducedEmf(double magneticFluxRate) { return -magneticFluxRate; }
inline double magneticCirculation(double current, double electricFluxRate) {
    return mu0 * (current + epsilon0 * electricFluxRate);
}

// Linearly polarized plane wave in vacuum. E along y, B along z.
struct PlaneWave {
    double amplitude, frequency;
    int direction;
    PlaneWave(double electricAmplitude, double hz, int sign = 1)
        : amplitude(electricAmplitude), frequency(hz), direction(sign) {
        if (!(hz > 0 && std::isfinite(hz) && electricAmplitude >= 0 &&
              std::isfinite(electricAmplitude)) ||
            (sign != 1 && sign != -1))
            throw std::domain_error("Invalid plane wave");
    }
    double wavelength() const { return c / frequency; }
    double electric(double x, double t) const {
        return amplitude * std::cos(2 * pi * (x / wavelength() - direction * frequency * t));
    }
    double magnetic(double x, double t) const { return direction * electric(x, t) / c; }
    double meanIntensity() const { return epsilon0 * c * amplitude * amplitude / 2; }
};
} // namespace majorana::em
