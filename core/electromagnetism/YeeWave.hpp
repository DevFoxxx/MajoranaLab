#pragma once
#include "Fields.hpp"
#include <vector>

namespace majorana::em {

// One wavelength on a periodic Yee lattice in vacuum. E_y lives on nodes
// at integer times, c B_z on cell centres half a time step behind E_y.
// Both arrays thus carry the same units (V/m).
class YeeWave {
    std::vector<double> electric_, scaledMagnetic_;
    double dx_, dt_, courant_;

  public:
    explicit YeeWave(const PlaneWave& wave, int cells, double courant = 0.5) : courant_(courant) {
        if (cells < 3 || !(courant > 0 && courant <= 1))
            throw std::domain_error("Use at least three cells and 0 < c dt/dx <= 1");
        dx_ = wave.wavelength() / cells;
        dt_ = courant * dx_ / c;
        if (!(dt_ > 0 && std::isfinite(dt_)))
            throw std::domain_error("Time step outside floating point range");
        electric_.resize(cells);
        scaledMagnetic_.resize(cells);
        for (int i = 0; i < cells; ++i) {
            electric_[i] = wave.electric(i * dx_, 0);
            scaledMagnetic_[i] = c * wave.magnetic((i + 0.5) * dx_, -dt_ / 2);
        }
    }

    double stepTime() const { return dt_; }
    double spacing() const { return dx_; }
    const std::vector<double>& electric() const { return electric_; }

    void step() {
        const auto n = electric_.size();
        for (std::size_t i = 0; i < n; ++i)
            scaledMagnetic_[i] -= courant_ * (electric_[(i + 1) % n] - electric_[i]);
        for (std::size_t i = 0; i < n; ++i)
            electric_[i] -= courant_ * (scaledMagnetic_[i] - scaledMagnetic_[(i + n - 1) % n]);
    }
};
} // namespace majorana::em
