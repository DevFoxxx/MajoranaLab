#pragma once
#include <cmath>
#include <numbers>
#include <stdexcept>
namespace majorana::fluids {
inline double positive(double x) {
    if (!(x > 0 && std::isfinite(x)))
        throw std::domain_error("Expected finite positive fluid property or dimension");
    return x;
}
// Steady incompressible flow, SI units. Signed flow rate in m^3/s.
struct Section {
    double radius, height;
};
inline double speed(double flow, Section s) {
    double r = positive(s.radius);
    return flow / (std::numbers::pi * r * r);
}
inline double bernoulli(double density, double flow, Section inlet, Section outlet, double pressure,
                        double g = 9.80665) {
    double u = speed(flow, inlet), v = speed(flow, outlet);
    return pressure +
           positive(density) * (0.5 * (u * u - v * v) + g * (inlet.height - outlet.height));
}
inline double reynolds(double density, double velocity, double diameter, double viscosity) {
    return positive(density) * std::abs(velocity) * positive(diameter) / positive(viscosity);
}
// Fully developed laminar flow in a straight circular pipe.
inline double poiseuille(double pressureDrop, double radius, double length, double viscosity) {
    return std::numbers::pi * pressureDrop * std::pow(positive(radius), 4) /
           (8 * positive(viscosity) * positive(length));
}
} // namespace majorana::fluids
