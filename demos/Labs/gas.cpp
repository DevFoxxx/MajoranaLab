#include "Lab.hpp"
#include "thermal/IdealGas.hpp"
using namespace lab;
using namespace majorana::thermal;
struct Gas {
    IdealGas gas{1};
    State start{300, 0.025};
    Process path = Process::Isothermal;
    double ratio = 1, target = 2;
    void key(sf::Keyboard::Key k) {
        if (k >= sf::Keyboard::Num1 && k <= sf::Keyboard::Num4) {
            path = static_cast<Process>(k - sf::Keyboard::Num1);
            ratio = 1;
        }
        if (k == sf::Keyboard::Left || k == sf::Keyboard::Right)
            target = std::clamp(target + (k == sf::Keyboard::Left ? -0.1 : 0.1), 0.5, 2.);
    }
    void draw(Canvas &c, double dt) {
        ratio += std::clamp(target - ratio, -dt * 0.25, dt * 0.25);
        auto change = gas.process(start, path, ratio);
        auto b = change.finalState;
        auto point = [&](double x) {
            auto s = gas.process(start, path, x).finalState;
            return Point(80 + 11000 * s.volume, 505 - 0.0011 * gas.pressure(s));
        };
        c.label(42, 100, "Pressure (kPa)");
        for (int p = 0; p <= 300; p += 100) {
            float y = 505 - 1.1f * p;
            c.label(36, y - 10, std::to_string(p), 14);
            c.line({80, y}, {660, y}, Color(45, 65, 90));
        }
        c.line({80, 135}, {80, 505});
        c.line({80, 505}, {660, 505});
        for (int v = 10; v <= 50; v += 10)
            c.label(69 + 11 * v, 515, std::to_string(v), 14);
        c.label(575, 515, "V (L)", 15);
        for (int i = 1; i <= 150; i++) {
            double x = 0.5 + i * 0.01;
            c.line(point(x - 0.01), point(x), blue);
            c.line(point(1 + (ratio - 1) * (i - 1) / 150), point(1 + (ratio - 1) * i / 150), mint);
        }
        c.dot(point(1), 7, gold);
        c.dot(point(ratio), 5, mint);
        const char *names[] = {"Isothermal", "Adiabatic", "Isobaric", "Isochoric"};
        c.showDetails();
        c.label(734, 125, names[int(path)], 23, mint);
        c.label(734, 170,
                std::string(path == Process::Isochoric ? "Target T/T0   " : "Target V/V0   ") +
                    number(target));
        c.label(734, 208, "T     " + number(b.temperature) + " K");
        c.label(734, 244, "V     " + number(b.volume * 1000) + " L");
        c.label(734, 280, "P     " + number(gas.pressure(b) / 1000) + " kPa");
        c.label(734, 320, "Work out   " + number(change.work) + " J");
        c.label(734, 356, "Heat in      " + number(change.heat) + " J");
        c.label(734, 392,
                "dU    " + number(gas.internalEnergy(b) - gas.internalEnergy(start)) + " J");
        c.label(734, 428, "dS    " + number(change.entropy) + " J/K");
        c.label(734, 488, "PV = nRT     dU = Q - W", 18, gold);
    }
};
int main() {
    return run<Gas>(majorana::study::gas, "Ideal gas    /    1 mol",
                    "1-4   process      Left / Right   target ratio");
}
