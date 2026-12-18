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
inline double finiteValue(double x) {
    if (!std::isfinite(x))
        throw std::domain_error("Expected a finite fluid parameter");
    return x;
}
// Steady incompressible flow, SI units. Signed flow rate in m^3/s.
struct Section {
    double radius, height;
};
inline double speed(double flow, Section s) {
    double r = positive(s.radius);
    return finiteValue(flow) / (std::numbers::pi * r * r);
}
inline double bernoulli(double density, double flow, Section inlet, Section outlet, double pressure,
                        double g = 9.80665) {
    double u = speed(flow, inlet), v = speed(flow, outlet);
    return finiteValue(pressure) +
           positive(density) *
               (0.5 * (u * u - v * v) + finiteValue(g) * finiteValue(inlet.height - outlet.height));
}
inline double reynolds(double density, double velocity, double diameter, double viscosity) {
    return positive(density) * std::abs(finiteValue(velocity)) * positive(diameter) /
           positive(viscosity);
}
// Fully developed laminar flow of a Newtonian fluid in a straight circular pipe.
inline double poiseuille(double pressureDrop, double radius, double length, double viscosity) {
    return std::numbers::pi * finiteValue(pressureDrop) * std::pow(positive(radius), 4) /
           (8 * positive(viscosity) * positive(length));
}
// Axial velocity (m/s) at distance r from the centreline. No slip at r=radius.
inline double pipeVelocity(double pressureDrop, double radius, double length, double viscosity,
                           double r) {
    positive(radius);
    if (!(r >= 0 && r <= radius))
        throw std::domain_error("Probe lies outside the pipe");
    return finiteValue(pressureDrop) * (radius - r) * (radius + r) /
           (4 * positive(length) * positive(viscosity));
}
// Annular midpoint quadrature of the velocity profile, independent of the closed-form integral.
inline double integratedFlow(double pressureDrop, double radius, double length, double viscosity,
                             int rings) {
    if (rings < 1)
        throw std::domain_error("At least one annulus required");
    const double dr = positive(radius) / rings;
    double flow = 0;
    for (int i = 0; i < rings; ++i) {
        double r = (i + .5) * dr;
        flow += 2 * std::numbers::pi * r * dr *
                pipeVelocity(pressureDrop, radius, length, viscosity, r);
    }
    return flow;
}
} // namespace majorana::fluids
