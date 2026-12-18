#pragma once

#include <algorithm>
#include <cmath>
#include <numbers>
#include <stdexcept>

namespace majorana {

// Horizontal motion in SI units. The optional spring has equilibrium at x=0.
// Use the same coefficient for limiting static and kinetic Coulomb friction.
struct WorkTrack {
    double mass = 5, x = 0, v = 0;
    double appliedWork = 0, frictionWork = 0, springWork = 0;
    double initialK = 0;

    double kinetic() const { return mass * v * v / 2; }
    double netWork() const { return appliedWork + frictionWork + springWork; }
    void startMeasurement() {
        initialK = kinetic();
        appliedWork = frictionWork = springWork = 0;
    }

    void impulse(double J) {
        if (!(mass > 0) || !std::isfinite(mass) || !std::isfinite(J))
            throw std::domain_error("Invalid impulse or mass");
        double dv = J / mass;
        appliedWork += J * (v + dv / 2);
        v += dv;
    }

    double friction(double drive, double limit) const {
        if (!(limit >= 0) || !std::isfinite(limit) || !std::isfinite(drive) || !std::isfinite(v))
            throw std::domain_error("Invalid contact force or velocity");
        return v == 0 ? -std::clamp(drive, -limit, limit) : -std::copysign(limit, v);
    }

    // Exact constant-force or shifted harmonic arc between changes in direction.
    // Split at each velocity zero so friction cannot accelerate a stopped body.
    void advance(double dt, double applied, double limit, double k) {
        if (!(mass > 0 && dt >= 0 && limit >= 0 && k >= 0) ||
            !std::isfinite(dt + mass + limit + k) || !std::isfinite(applied))
            throw std::domain_error("Invalid work track parameters");

        while (dt > 0) {
            double drive = applied - k * x;
            double f = friction(drive, limit);
            double a = (drive + f) / mass;
            if (v == 0 && a == 0)
                break;

            double dx, nextV, h = dt;
            bool stops = false;
            if (k == 0) {
                if (v * a < 0 && -v / a <= dt) {
                    h = -v / a;
                    stops = true;
                }
                dx = h * (v + h * a / 2);
                nextV = v + a * h;
            } else {
                double w = std::sqrt(k / mass);
                if (limit > 0) {
                    // v(t) = v cos(wt) + (a/w) sin(wt)
                    double angle = v == 0 ? std::numbers::pi : std::atan2(-v * w, a);
                    if (angle <= 0)
                        angle += std::numbers::pi;
                    if (angle > 0 && angle / w <= dt) {
                        h = angle / w;
                        stops = true;
                    }
                }
                double s = std::sin(w * h) / w;
                double u = std::sin(w * h / 2) / w;
                dx = v * s + 2 * a * u * u;
                nextV = v * std::cos(w * h) + a * s;
            }
            appliedWork += applied * dx;
            frictionWork += f * dx;
            springWork -= k * (x + dx / 2) * dx;
            x += dx;
            v = stops ? 0 : nextV;
            if (dt - h == dt)
                throw std::overflow_error("Time step too large for contact resolution");
            dt -= h;
        }
    }
};

} // namespace majorana
