#pragma once
#include "Relativity.hpp"
#include <optional>
#include <numbers>

namespace majorana::modern {
// Relativistically valid for a free massive particle. Energy in J, wavelength in m.
inline double matterWavelength(double mass, double kinetic) {
    detail::positive(mass);
    detail::positive(kinetic);
    return planck / (std::sqrt(kinetic) * std::sqrt(2 * mass + kinetic / (c * c)));
}

inline double photonEnergy(double wavelength) {
    detail::positive(wavelength);
    return planck * c / wavelength;
}

// Empty below threshold. A zero value instead denotes emission at threshold.
inline std::optional<double> photoelectronEnergy(double wavelength, double workFunction) {
    detail::positive(workFunction);
    const double energy = photonEnergy(wavelength);
    if (energy < workFunction)
        return std::nullopt;
    return energy - workFunction;
}
// Average intensity of equal point sources across one finite detector bin.
// Paraxial approximation. The caller normalizes over the accepted window.
inline double fringeWeight(double center, double width, double spacing, bool recorded) {
    detail::positive(width);
    detail::positive(spacing);
    if (!std::isfinite(center))
        throw std::domain_error("Invalid detector position");
    if (recorded)
        return 1;
    const double u = std::numbers::pi * width / spacing;
    const double visibility = u == 0 ? 1 : std::sin(u) / u;
    return 1 + visibility * std::cos(2 * std::numbers::pi * center / spacing);
}
} // namespace majorana::modern
