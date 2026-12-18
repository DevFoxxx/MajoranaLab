#pragma once
#include <algorithm>
#include <cmath>
#include <numbers>
#include <optional>
#include <stdexcept>

namespace majorana::optics {
inline constexpr double halfPi = std::numbers::pi / 2;
inline void checkIndex(double n) {
    if (!(n > 0 && std::isfinite(n)))
        throw std::domain_error("Expected positive finite refractive index");
}
inline std::optional<double> criticalAngle(double n1, double n2) {
    checkIndex(n1);
    checkIndex(n2);
    if (n1 <= n2)
        return std::nullopt;
    return std::asin(n2 / n1);
}
// Signed angles in radians from the interface normal. Empty means total reflection.
inline std::optional<double> refraction(double n1, double n2, double incident) {
    auto threshold = criticalAngle(n1, n2);
    if (!(std::abs(incident) <= halfPi))
        throw std::domain_error("Incident ray must approach the interface");
    if (threshold) {
        if (std::abs(incident) > *threshold)
            return std::nullopt;
        if (std::abs(incident) == *threshold)
            return std::copysign(halfPi, incident);
    }
    if (n1 == n2)
        return incident;
    return std::asin(std::clamp(n1 * std::sin(incident) / n2, -1., 1.));
}

// Power fractions for a stationary lossless, non-magnetic dielectric interface.
struct Reflectance {
    double s, p;
    double unpolarized() const { return (s + p) / 2; }
};
inline Reflectance fresnel(double n1, double n2, double incident) {
    auto transmitted = refraction(n1, n2, incident);
    if (n1 == n2)
        return {0, 0};
    if (!transmitted || std::abs(*transmitted) == halfPi || std::abs(incident) == halfPi)
        return {1, 1};
    auto power = [](double a, double b) {
        double ratio = (a - b) / (a + b);
        return ratio * ratio;
    };
    const double ci = std::cos(incident), ct = std::cos(*transmitted);
    return {power(n1 * ci, n2 * ct), power(n2 * ci, n1 * ct)};
}

// Equal, in-phase, uniformly illuminated slits in the scalar far-field model.
// Width zero gives the ideal point-slit limit. All lengths are in metres.
inline double doubleSlit(double wavelength, double spacing, double angle, double width = 0) {
    if (!(wavelength > 0 && spacing > 0 && std::isfinite(wavelength) && std::isfinite(spacing) &&
          std::isfinite(angle) && width >= 0 && width <= spacing))
        throw std::domain_error("Invalid double slit parameters");
    const double phase = std::numbers::pi * std::sin(angle) / wavelength;
    const double a = std::cos(spacing * phase);
    const double beta = width * phase;
    const double envelope = beta == 0 ? 1 : std::sin(beta) / beta;
    return a * a * envelope * envelope;
}
} // namespace majorana::optics
