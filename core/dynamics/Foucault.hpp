#pragma once
#include "../math/Vector2.hpp"
#include <numbers>

namespace majorana::dynamics {
// Local east/north coordinates. Small oscillations with a constant vertical
// component of Earth's rotation. Release from rest at the eastern turning point.
class FoucaultPendulum {
    double amplitude_, rate_, frequency_;

  public:
    static constexpr double siderealDay = 86164.0905; // s
    FoucaultPendulum(double length, double latitude, double amplitude, double gravity = 9.81) {
        if (!(length > 0 && std::isfinite(length) && std::abs(latitude) <= std::numbers::pi / 2 &&
              amplitude >= 0 && amplitude <= .1 * length && gravity > 0 && std::isfinite(gravity)))
            throw std::domain_error("Invalid small-angle pendulum");
        amplitude_ = amplitude;
        rate_ = -2 * std::numbers::pi / siderealDay * std::sin(latitude);
        frequency_ = std::sqrt(gravity / length + rate_ * rate_);
    }

    double precessionRate() const { return rate_; } // rad/s, positive counterclockwise
    double swingPeriod() const { return 2 * std::numbers::pi / frequency_; }
    Vec2 position(double seconds) const {
        if (!std::isfinite(seconds))
            throw std::domain_error("Invalid pendulum time");
        const double phase = frequency_ * seconds;
        // The small transverse component cancels the frame velocity at release.
        Vec2 local{amplitude_ * std::cos(phase),
                   -amplitude_ * rate_ / frequency_ * std::sin(phase)};
        return local.rotated(rate_ * seconds);
    }
};
} // namespace majorana::dynamics
