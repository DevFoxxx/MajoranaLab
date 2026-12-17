#pragma once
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
// Signed angles in radians from the interface normal. Empty means total reflection.
inline std::optional<double> refraction(double n1, double n2, double incident) {
    checkIndex(n1);
    checkIndex(n2);
    if (!(std::abs(incident) <= halfPi))
        throw std::domain_error("Incident ray must approach the interface");
    double sine = n1 / n2 * std::sin(incident);
    if (std::abs(sine) > 1)
        return std::nullopt;
    return std::asin(sine);
}
inline std::optional<double> criticalAngle(double n1, double n2) {
    checkIndex(n1);
    checkIndex(n2);
    if (n1 <= n2)
        return std::nullopt;
    return std::asin(n2 / n1);
}
// Equal coherent point slits in the far field. All lengths in metres.
inline double doubleSlit(double wavelength, double spacing, double angle) {
    if (!(wavelength > 0 && spacing > 0 && std::isfinite(wavelength) && std::isfinite(spacing) &&
          std::isfinite(angle)))
        throw std::domain_error("Invalid double slit parameters");
    double a = std::cos(std::numbers::pi * spacing * std::sin(angle) / wavelength);
    return a * a;
}
} // namespace majorana::optics
