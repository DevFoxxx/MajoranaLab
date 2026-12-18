#include "Lab.hpp"
#include "thermal/IdealGas.hpp"
#include <string_view>
using namespace lab;
using namespace majorana::thermal;

namespace {
struct Gas {
    double moles = 1, initialT = 300, litres = 25;
    bool diatomic = false, free = false;
    Process path = Process::Isothermal;
    double ratio = 1, target = 2;
    int intervals = 32;

    void topic(std::string_view id) {
        if (id == "entropy")
            preset(2);
    }
    void preset(int index) {
        *this = Gas{};
        if (index == 1) {
            path = Process::Adiabatic;
            diatomic = true;
            target = .5;
        }
        free = index == 2;
    }
    void key(sf::Keyboard::Key k) {
        if (k >= sf::Keyboard::Num1 && k <= sf::Keyboard::Num5) {
            free = k == sf::Keyboard::Num5;
            path = free ? Process::Isothermal : static_cast<Process>(k - sf::Keyboard::Num1);
            if (free && target <= 1)
                target = 2;
        } else if (k == sf::Keyboard::Left || k == sf::Keyboard::Right) {
            target = std::clamp(target + (k == sf::Keyboard::Left ? -.1 : .1), free ? 1. : .5, 2.);
            return;
        } else if (k == sf::Keyboard::Up || k == sf::Keyboard::Down) {
            initialT = std::clamp(initialT + (k == sf::Keyboard::Down ? -25. : 25.), 200., 600.);
        } else if (k == sf::Keyboard::V)
            litres = litres >= 50 ? 10 : litres + 5;
        else if (k == sf::Keyboard::N)
            moles = moles >= 4 ? .5 : moles + .5;
        else if (k == sf::Keyboard::C)
            diatomic = !diatomic;
        else if (k == sf::Keyboard::H) {
            intervals = intervals == 128 ? 8 : intervals * 4;
            return;
        } else
            return;
        ratio = 1;
    }

    void draw(Canvas& c, double dt) {
        const IdealGas gas(moles, (diatomic ? 2.5 : 1.5) * R);
        const State start{initialT, litres * .001};
        ratio += std::clamp(target - ratio, -dt * .25, dt * .25);
        auto change = free ? gas.freeExpansion(start, target) : gas.process(start, path, ratio);
        auto b = change.finalState;
        const double deltaU = gas.internalEnergy(b) - gas.internalEnergy(start);
        const double spanP = std::ceil(3.3 * gas.pressure(start) / 1000);
        auto point = [&](State s) {
            return Point(90 + 540 * s.volume / (2 * start.volume),
                         422 - 254 * gas.pressure(s) / (1000 * spanP));
        };
        c.label(35, 97, "Pressure / kPa", 16);
        c.label(255, 97, "Initial", 16, gold);
        c.label(350, 97, free ? "Final equilibrium" : "Current state", 16, mint);
        c.label(35, 128,
                free ? "Isolated expansion   /   no equilibrium path"
                     : "Shading = signed work magnitude    |    blue = available path",
                15);
        for (int i = 0; i <= 4; i++) {
            float y = 422 - 254 * i / 4.f;
            c.label(26, y - 9, number(spanP * i / 4, 0), 13);
            c.line({90, y}, {650, y}, Color(49, 70, 95));
            float x = 90 + 135 * i;
            c.label(x - 6, 432, number(litres * i / 2, 1), 13);
        }
        c.line({90, 165}, {90, 422});
        c.label(532, 459, "Volume / L", 15);
        if (!free) {
            auto curve = [&](double factor) {
                return point(gas.process(start, path, factor).finalState);
            };
            Point prev = curve(.5);
            for (int i = 1; i <= 180; ++i) {
                auto next = curve(.5 + 1.5 * i / 180);
                c.line(prev, next, blue);
                prev = next;
            }
            prev = point(start);
            for (int i = 1; i <= 270; ++i) {
                auto next = curve(1 + (ratio - 1) * i / 270);
                if (path != Process::Isochoric)
                    c.line(next, {next.x, 422}, Color(31, 83, 100));
                c.line(prev, next, mint);
                prev = next;
            }
        }
        c.dot(point(start), 7, gold);
        c.dot(point(b), 5, mint);

        const char* names[] = {"Isothermal", "Adiabatic", "Isobaric", "Isochoric"};
        c.label(34, 491, "1  Fixed T     2  Adiabatic     3  Fixed P     4  Fixed V     5  Vacuum",
                15);
        c.label(
            34, 520,
            "L/R   target ratio     U/D   initial T     V   initial volume     C   heat capacity",
            14, gold);
        c.showDetails();
        c.label(734, 118, free ? "Free expansion" : names[int(path)], 22, mint);
        c.label(734, 157, number(moles, 1) + " mol     Cv = " + (diatomic ? "5R/2" : "3R/2"), 16);
        c.label(734, 184, "Start    " + number(initialT, 0) + " K     " + number(litres, 0) + " L",
                16);
        c.label(734, 211,
                std::string(path == Process::Isochoric ? "Target T/T0   " : "Target V/V0   ") +
                    number(target, 1),
                16);
        c.label(734, 246, number(b.temperature, 1) + " K     " + number(1000 * b.volume, 2) + " L",
                17, mint);
        c.label(734, 275, "P    " + number(gas.pressure(b) / 1000) + " kPa", 17, mint);
        c.label(734, 311, "W out    " + number(change.work) + " J", 16);
        c.label(734, 338, "Q in       " + number(change.heat) + " J", 16);
        c.label(734, 365, "Delta U  " + number(deltaU) + " J", 16);
        c.label(734, 392, "Delta S  " + number(change.entropy, 3) + " J/K", 16);
        if (free) {
            c.label(734, 441, "Vacuum   /   P_ext = 0", 16, gold);
            c.label(734, 474, "Same endpoints as 1", 15);
            c.label(734, 500, "Entropy generated internally", 15);
        } else {
            double estimate = gas.trapezoidalWork(start, path, ratio, intervals);
            c.label(734, 441, "Trapezoids   /   " + std::to_string(intervals) + " intervals", 16,
                    gold);
            c.label(734, 474, "W num    " + number(estimate, 3) + " J", 15);
            c.label(734, 500, "|error|     " + number(std::abs(estimate - change.work), 4) + " J",
                    15);
        }
        c.formula("Delta U = Q - W    (J)", number(deltaU) + " = " + number(change.heat) + " - (" +
                                                number(change.work) + ")");
    }
};
} // namespace
int run_gas_demo(sf::RenderWindow& window, std::string_view topic) {
    return lab::run<Gas>(window, topic, majorana::study::gas, "Ideal gas",
                         "1-5 path    Arrows ratio/T    N mol    V vol    C Cv    H mesh");
}
