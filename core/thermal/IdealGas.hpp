#pragma once
#include <cmath>
#include <stdexcept>

namespace majorana::thermal {
inline constexpr double R = 8.31446261815324; // J/(mol K)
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
    double pressure(State s) const {
        return positive(n * R * positive(s.temperature) / positive(s.volume));
    }
    double internalEnergy(State s) const {
        positive(s.volume);
        return positive(n * cv * positive(s.temperature));
    }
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
        default:
            throw std::domain_error("Unknown ideal gas process");
        }
        return {b, work, internalEnergy(b) - internalEnergy(a) + work, entropyChange(a, b)};
    }

    // Isolated Joule expansion into vacuum. Only the initial and final states
    // are equilibria. There is no quasi-static pressure curve between them.
    Change freeExpansion(State a, double volumeRatio) const {
        if (!(volumeRatio >= 1))
            throw std::domain_error("Free expansion cannot compress the gas");
        State b{a.temperature, positive(a.volume * volumeRatio)};
        return {b, 0, 0, entropyChange(a, b)};
    }

    // Estimate quasi-static work directly from samples of the P-V curve.
    double trapezoidalWork(State a, Process path, double ratio, int intervals) const {
        if (intervals < 1)
            throw std::domain_error("Positive interval count required");
        positive(ratio);
        double work = 0;
        State last = a;
        for (int i = 0; i < intervals; ++i) {
            const auto next =
                process(a, path, std::lerp(1., ratio, (i + 1.) / intervals)).finalState;
            work += (next.volume - last.volume) * (pressure(last) + pressure(next)) / 2;
            last = next;
        }
        return work;
    }
};
} // namespace majorana::thermal
