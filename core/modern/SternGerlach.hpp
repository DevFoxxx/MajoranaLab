#pragma once
#include <cmath>
#include <numbers>
#include <stdexcept>

namespace majorana::modern {
enum class SpinFilter { Both, Plus, Minus, Bypass };

// An ideal +z source, an optional measurement along n, then a z measurement.
// Probabilities are per prepared atom, including those stopped by the filter.
struct SpinOutcomes {
    double positive, negative, blocked;
};

inline double spinOverlap(double angle) {
    if (!(angle >= 0 && angle <= std::numbers::pi))
        throw std::domain_error("Spin axes must subtend an angle between zero and pi");
    if (angle == std::numbers::pi)
        return 0;
    const double amplitude = std::cos(angle / 2);
    return amplitude * amplitude;
}

inline SpinOutcomes sternGerlach(double angle, SpinFilter filter) {
    const double p = spinOverlap(angle), q = 1 - p;
    switch (filter) {
    case SpinFilter::Both:
        // Measured paths are distinguishable. Add probabilities, not amplitudes.
        return {p * p + q * q, 2 * p * q, 0};
    case SpinFilter::Plus:
        return {p * p, p * q, q};
    case SpinFilter::Minus:
        return {q * q, p * q, p};
    case SpinFilter::Bypass:
        return {1, 0, 0};
    }
    throw std::domain_error("Invalid spin filter");
}
} // namespace majorana::modern
