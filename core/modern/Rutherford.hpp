#pragma once
#include "../electromagnetism/Fields.hpp"
#include <algorithm>

namespace majorana::modern {
// Exact nonrelativistic alpha orbit in the repulsive field of a fixed nucleus.
// The beam arrives from x = -infinity at y = impact. All quantities are SI.
class RutherfordOrbit {
    double a_, b_, q_, speed_;

  public:
    static constexpr double alphaMass = 6.644657345e-27; // kg
    struct State {
        Vec2 position, velocity;
        double time; // relative to closest approach
    };

    RutherfordOrbit(int atomicNumber, double energy, double impact) {
        if (atomicNumber <= 0 || !(energy > 0 && std::isfinite(energy)) || !std::isfinite(impact))
            throw std::domain_error("Invalid scattering configuration");
        // a = k (2e)(Ze) / (2E). q is the focus-to-centre distance.
        a_ = em::k * atomicNumber * em::elementaryCharge * em::elementaryCharge / energy;
        b_ = impact;
        q_ = std::hypot(a_, b_);
        speed_ = std::sqrt(2 * energy / alphaMass);
    }

    double semiAxis() const { return a_; }
    double closestApproach() const { return q_ + a_; }
    double anomalyAtRadius(double radius) const {
        if (!(radius >= closestApproach() && std::isfinite(radius)))
            throw std::domain_error("Unreachable scattering radius");
        return std::acosh(std::max(1., (radius - a_) / q_));
    }
    double deflection() const { return (b_ < 0 ? -2 : 2) * std::atan2(a_, std::abs(b_)); }

    // The hyperbola parameter u increases with time, with dt/du = r / speed.
    State atAnomaly(double u) const {
        if (!std::isfinite(u))
            throw std::domain_error("Invalid hyperbolic anomaly");
        // Combine cosh(u) + sinh(u) before evaluation. Subtracting the large
        // incoming terms would erase the transverse offset on the asymptote.
        const double outgoing = std::exp(u), incoming = std::exp(-u);
        if (!std::isfinite(outgoing) || !std::isfinite(incoming))
            throw std::overflow_error("Hyperbolic anomaly exceeds numerical range");
        const double xIn = .5 * q_ * incoming;
        const double xOut = .5 * (std::abs(b_) - a_) * ((std::abs(b_) + a_) / q_) * outgoing;
        const double yOut = b_ * (a_ / q_) * outgoing;
        return {{xOut - xIn - a_, b_ + yOut},
                Vec2{xOut + xIn, yOut} * (speed_ / (a_ + q_ * std::cosh(u))),
                (a_ * u + q_ * std::sinh(u)) / speed_};
    }

    State atTime(double seconds) const {
        if (!std::isfinite(seconds))
            throw std::domain_error("Invalid flight time");
        const double distance = std::abs(seconds) * speed_;
        double lo = 0, hi = std::asinh(distance / q_);
        for (int i = 0; i < 52; ++i) {
            double mid = (lo + hi) / 2;
            if (a_ * mid + q_ * std::sinh(mid) < distance)
                lo = mid;
            else
                hi = mid;
        }
        return atAnomaly(std::copysign((lo + hi) / 2, seconds));
    }
};
} // namespace majorana::modern
