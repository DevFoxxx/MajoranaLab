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

struct SlitIllumination {
    bool first = true, second = true, coherent = true;
    double phase = 0; // Added phase of the second aperture in radians.
};

// Scalar far field, referenced to the on-axis intensity with both slits in phase.
// Closing a slit leaves the incident irradiance at the other slit unchanged.
inline double slitIntensity(double wavelength, double spacing, double angle, double width,
                            SlitIllumination light) {
    if (!(wavelength > 0 && spacing > 0 && std::isfinite(wavelength) && std::isfinite(spacing) &&
          std::isfinite(angle) && width >= 0 && width <= spacing && std::isfinite(light.phase)))
        throw std::domain_error("Invalid double slit parameters");
    const double phase = std::numbers::pi * std::sin(angle) / wavelength;
    const double beta = width * phase;
    const double envelope = beta == 0 ? 1 : std::sin(beta) / beta;
    if (!light.first || !light.second || !light.coherent)
        return (light.first + light.second) * .25 * envelope * envelope;
    const double amplitude = std::cos(spacing * phase + light.phase / 2);
    return amplitude * amplitude * envelope * envelope;
}

// Equal, in-phase slits. Width zero gives point sources. Lengths are in metres.
inline double doubleSlit(double wavelength, double spacing, double angle, double width = 0) {
    return slitIntensity(wavelength, spacing, angle, width, {});
}
} // namespace majorana::optics
