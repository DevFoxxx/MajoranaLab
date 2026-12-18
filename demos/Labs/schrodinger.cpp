#include "Lab.hpp"
#include "modern/QuantumWell.hpp"

namespace {
using namespace lab;
using namespace majorana::modern;
struct Quantum {
    int width = 10; // tenths of a nanometre
    int mode = 1, quarters = 2, phase = 0, intervals = 64;
    double pending = 0;
    WellSolver solver = prepare();

    WellSolver prepare() const {
        return WellSolver(WellState(width * 1e-10, electronMass, mode, quarters / 4.,
                                    phase * std::numbers::pi / 2),
                          intervals);
    }
    void preset(int index) {
        *this = {};
        if (index == 0)
            quarters = 0;
        if (index == 2) {
            mode = 5;
            intervals = 32;
            phase = 1;
        }
        solver = prepare();
    }
    void topic(std::string_view id) {
        if (id == "schrodinger")
            preset(0);
    }
    void key(sf::Keyboard::Key k) {
        using K = sf::Keyboard;
        switch (k) {
        case K::Left:
            mode = std::max(1, mode - 1);
            break;
        case K::Right:
            mode = std::min(6, mode + 1);
            break;
        case K::Up:
            width = std::min(30, width + 1);
            break;
        case K::Down:
            width = std::max(5, width - 1);
            break;
        case K::W:
            quarters = (quarters + 1) % 5;
            break;
        case K::A:
            phase = (phase + 1) % 4;
            break;
        case K::G:
            intervals = (intervals == 128 ? 32 : 2 * intervals);
            break;
        default:
            return;
        }
        solver = prepare();
        pending = 0;
    }

    void draw(Canvas& canvas, double dt) {
        const auto& state = solver.state();
        // One beat per four seconds, with a fixed dt within each preparation.
        const int steps = 8 * intervals;
        pending += dt * steps / 4;
        const double h = state.beatPeriod() / steps;
        while (pending >= 1) {
            solver.advance(h);
            pending -= 1;
        }
        const double L = state.width();
        canvas.label(38, 99, "Probability density   L |ψ|²", 17, mint);
        canvas.label(476, 99, "Crank-Nicolson", 15, gold);
        canvas.label(38, 327, "Real part   √L Re(ψ)", 17, mint);
        canvas.label(477, 327, "Exact solution", 15, mint);
        for (float x : {44.f, 656.f}) {
            canvas.line({x, 135}, {x, 304});
            canvas.line({x, 362}, {x, 508});
        }
        for (float y : {304.f, 435.f})
            canvas.line({44, y}, {656, y});
        canvas.label(40, 519, "0", 15);
        canvas.label(574, 519, number(L * 1e9, 1) + " nm", 15);
        canvas.label(183, 519, "1 beat per 4 s of playback", 15);
        auto drawSamples = [&](int count, auto sample, Color color) {
            Point density, real;
            for (int j = 0; j <= count; ++j) {
                const float x = 44.f + 612.f * j / count;
                const auto scaled = sample(j) * std::sqrt(L);
                Point d(x, float(304 - 41 * std::norm(scaled)));
                Point r(x, float(435 - 35 * scaled.real()));
                if (j > 0) {
                    canvas.line(density, d, color);
                    canvas.line(real, r, color);
                }
                density = d;
                real = r;
            }
        };
        drawSamples(500, [&](int j) { return state.exact(j * L / 500, solver.time()); }, mint);
        drawSamples(intervals, [&](int j) { return solver.sample(j); }, gold);
        canvas.showDetails();
        canvas.label(734, 119, "Electron in a box", 22, mint);
        canvas.label(734, 157,
                     "n = " + std::to_string(mode) + "      L = " + number(L * 1e9, 1) + " nm");
        canvas.label(734, 191,
                     "w = " + number(quarters / 4.) + "     φ = " + number(phase * .5, 1) + " pi");
        canvas.label(734, 225, "Time     " + number(solver.time() * 1e15, 3) + " fs");
        canvas.label(734, 259, "Beat     " + number(state.beatPeriod() * 1e15, 3) + " fs");
        canvas.label(734, 294, "MEAN ENERGY   /   eV", 15, gold);
        canvas.label(734, 326, "Exact      " + number(state.meanEnergy() / electronVolt, 6));
        canvas.label(734, 358, "Grid        " + number(solver.meanEnergy() / electronVolt, 6));
        canvas.label(734, 401, "DISCRETE PROBABILITY", 15, gold);
        canvas.label(734, 433, number(solver.probability(), 10));
        canvas.label(
            734, 481,
            "N = " + std::to_string(intervals) + "      dt = " + number(h * 1e18, 3) + " as", 16);
        canvas.formula("En = n² h² / (8 m L²)",
                       "E" + std::to_string(mode) + " = " +
                           number(state.energy(mode) / electronVolt, 4) + " eV     E" +
                           std::to_string(mode + 1) + " = " +
                           number(state.energy(mode + 1) / electronVolt, 4) + " eV");
    }
};
} // namespace
int run_schrodinger_demo(sf::RenderWindow& window, std::string_view topic) {
    return lab::run<Quantum>(
        window, topic, majorana::study::schrodinger, "Schrödinger evolution",
        "Left / Right   n    Up / Down   L    W   weight    A   phase    G   grid");
}
