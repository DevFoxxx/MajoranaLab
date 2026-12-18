#pragma once
#include "Relativity.hpp"
#include <complex>
#include <limits>
#include <numbers>
#include <vector>

namespace majorana::modern {
inline constexpr double hbar = planck / (2 * std::numbers::pi);
using Amplitude = std::complex<double>;

// A free nonrelativistic particle strictly confined to [0,L]. The initial wave
// contains adjacent sine modes n and n+1 with relative phase in radians.
class WellState {
    double width_, mass_;
    int lower_;
    double occupation_, phase_;

  public:
    WellState(double width, double mass, int lower, double upperOccupation, double phase)
        : width_(width), mass_(mass), lower_(lower), occupation_(upperOccupation), phase_(phase) {
        detail::positive(width);
        detail::positive(mass);
        if (lower < 1 || lower >= std::numeric_limits<int>::max() ||
            !(upperOccupation >= 0 && upperOccupation <= 1) || !std::isfinite(phase))
            throw std::domain_error("Invalid quantum numbers, occupation or phase");
    }
    double width() const { return width_; }
    double mass() const { return mass_; }
    int lower() const { return lower_; }
    double energy(int n) const {
        if (n < 1)
            throw std::domain_error("Well mode indices start at one");
        double momentum = planck * n / (2 * width_);
        return momentum * momentum / (2 * mass_);
    }
    double meanEnergy() const { return std::lerp(energy(lower_), energy(lower_ + 1), occupation_); }
    double beatPeriod() const { return planck / (energy(lower_ + 1) - energy(lower_)); }
    Amplitude exact(double x, double time) const {
        if (!std::isfinite(x) || !std::isfinite(time))
            throw std::domain_error("Invalid position or time");
        if (x <= 0 || x >= width_)
            return {};
        auto mode = [&](int n, double phase) {
            double spatial = std::sqrt(2 / width_) * std::sin(n * std::numbers::pi * x / width_);
            return spatial * std::polar(1., phase - energy(n) * time / hbar);
        };
        return std::sqrt(1 - occupation_) * mode(lower_, 0) +
               std::sqrt(occupation_) * mode(lower_ + 1, phase_);
    }
};

// Uniform finite differences in x with zero endpoints. The Crank-Nicolson
// step solves (1 + i H dt / 2 hbar) psi' = (1 - i H dt / 2 hbar) psi
// by tridiagonal elimination, without any post-step normalization.
class WellSolver {
    WellState state_;
    int cells_;
    double dx_, time_ = 0;
    std::vector<Amplitude> psi_, upper_, rhs_;

  public:
    WellSolver(WellState state, int cells) : state_(state), cells_(cells) {
        if (cells <= state.lower() + 1)
            throw std::domain_error("Grid cannot resolve both modes");
        dx_ = state.width() / cells;
        const auto size = static_cast<std::size_t>(cells) + 1;
        psi_.resize(size);
        upper_.resize(size);
        rhs_.resize(size);
        for (int j = 1; j < cells; ++j)
            psi_[j] = state.exact(j * dx_, 0);
    }
    const WellState& state() const { return state_; }
    double time() const { return time_; }
    double spacing() const { return dx_; }
    int cells() const { return cells_; }
    Amplitude sample(int j) const { return psi_.at(j); }

    void advance(double dt) {
        detail::positive(dt);
        const Amplitude a(0, hbar * dt / (4 * state_.mass() * dx_ * dx_));
        for (int j = 1; j < cells_; ++j) {
            const auto diagonal = 1. + 2. * a + a * upper_[j - 1];
            upper_[j] = -a / diagonal;
            rhs_[j] =
                (psi_[j] + a * (psi_[j - 1] - 2. * psi_[j] + psi_[j + 1] + rhs_[j - 1])) / diagonal;
        }
        for (int j = cells_ - 1; j > 0; --j)
            psi_[j] = rhs_[j] - upper_[j] * psi_[j + 1];
        time_ += dt;
    }
    double probability() const {
        double sum = 0;
        for (auto z : psi_)
            sum += std::norm(z);
        return dx_ * sum;
    }
    double meanEnergy() const {
        double sum = 0;
        for (int j = 0; j < cells_; ++j)
            sum += std::norm(psi_[j + 1] - psi_[j]);
        return hbar * hbar * sum / (2 * state_.mass() * dx_);
    }
};
} // namespace majorana::modern
