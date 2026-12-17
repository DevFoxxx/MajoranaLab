#pragma once
#include <cmath>
#include <stdexcept>

namespace majorana::thermal {
inline constexpr double R = 8.31446261815324;
struct State {
    double temperature, volume;
}; // K, m^3
struct Change {
    State finalState;
    double work, heat, entropy;
}; // work by gas (J), heat in (J), gas entropy change (J/K)
enum class Process { Isothermal, Adiabatic, Isobaric, Isochoric };
class IdealGas {
    double n, cv;
    static double positive(double x) {
        if (!(x > 0 && std::isfinite(x)))
            throw std::domain_error("Expected positive finite gas parameters");
        return x;
    }

  public:
    explicit IdealGas(double moles, double molarCv = 1.5 * R)
        : n(positive(moles)), cv(positive(molarCv)) {}
    double pressure(State s) const { return n * R * positive(s.temperature) / positive(s.volume); }
    double internalEnergy(State s) const { return n * cv * positive(s.temperature); }
    double entropyChange(State a, State b) const {
        return n * (cv * std::log(positive(b.temperature) / positive(a.temperature)) +
                    R * std::log(positive(b.volume) / positive(a.volume)));
    }
    // Reversible paths. Ratio is final/initial volume, or temperature at fixed volume.
    Change process(State a, Process path, double ratio) const {
        positive(ratio);
        double p = pressure(a);
        State b = a;
        if (path != Process::Isochoric)
            b.volume *= ratio;
        double work = 0;
        switch (path) {
        case Process::Isothermal:
            work = n * R * a.temperature * std::log(ratio);
            break;
        case Process::Adiabatic:
            b.temperature *= std::pow(ratio, -R / cv);
            work = internalEnergy(a) - internalEnergy(b);
            break;
        case Process::Isobaric:
            b.temperature *= ratio;
            work = p * (b.volume - a.volume);
            break;
        case Process::Isochoric:
            b.temperature *= ratio;
            break;
        }
        return {b, work, internalEnergy(b) - internalEnergy(a) + work, entropyChange(a, b)};
    }
};
} // namespace majorana::thermal
