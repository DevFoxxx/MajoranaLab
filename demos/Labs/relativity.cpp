#include "Lab.hpp"
#include "modern/Relativity.hpp"

namespace {
using namespace lab;
using namespace majorana::modern;
struct Relativity {
    int percent = 80, centimetres = 100;
    bool proton = false;
    double nanoseconds = 0;

    void preset(int index) {
        *this = {};
        if (index == 0)
            percent = 10;
        if (index == 2) {
            percent = -99;
            proton = true;
        }
    }
    void topic(std::string_view id) {
        if (id == "mass_energy")
            proton = true;
    }
    void key(sf::Keyboard::Key k) {
        using K = sf::Keyboard;
        if (k == K::M)
            proton = !proton;
        percent = std::clamp(percent + (k == K::Right) - (k == K::Left), -99, 99);
        centimetres = std::clamp(centimetres + 10 * ((k == K::Up) - (k == K::Down)), 20, 200);
        // Every new speed describes a separate inertial run.
        if (k == K::Left || k == K::Right)
            nanoseconds = 0;
    }

    void draw(Canvas& canvas, double dt) {
        nanoseconds = std::fmod(nanoseconds + dt, 10.);
        const double beta = percent / 100.;
        const double velocity = beta * c;
        const double gamma = lorentzFactor(velocity);
        const double length = centimetres / (100. * gamma);
        const double ct = c * nanoseconds * 1e-9;
        const auto moving = boost({nanoseconds * 1e-9, beta * ct}, velocity);
        const auto energy = motion(proton ? 1.67262192595e-27 : electronMass, velocity);

        // Equal metres per pixel make both light lines exactly 45 degrees.
        auto point = [](double x, double ct) -> Point {
            return {float(350 + 94 * x), float(423 - 94 * ct)};
        };
        canvas.label(36, 94, "LAB FRAME   /   x and ct in metres", 16, mint);
        canvas.label(438, 94, "10 ns loop   /   1 ns per s", 15);
        for (int i = -3; i <= 3; ++i) {
            canvas.line(point(i, 0), point(i, 3), i == 0 ? muted : Color(39, 60, 86));
            canvas.label(point(i, 0).x - 7, 429, std::to_string(i), 14);
        }
        for (int i = 0; i <= 3; ++i) {
            canvas.line(point(-3, i), point(3, i), i == 0 ? muted : Color(39, 60, 86));
            if (i > 0)
                canvas.label(45, point(0, i).y - 10, std::to_string(i), 14);
        }
        canvas.label(40, 113, "ct", 13);
        canvas.label(648, 410, "x", 16);
        const auto origin = point(0, 0);
        for (int side : {-1, 1}) {
            canvas.line(origin, point(side * 3, 3), gold);
        }
        canvas.line(origin, point(beta * 3, 3), mint);
        canvas.line(point(-3, ct), point(3, ct), Color(80, 131, 192));
        canvas.dot(point(0, ct), 5, Color::White);
        canvas.dot(point(beta * ct, ct), 6, mint);

        // Compare lengths at a common origin, separate from the spacetime plot.
        canvas.label(51, 462, "Light  x = ±ct", 15, gold);
        canvas.label(51, 490, "Clock  x = vt", 15, mint);
        canvas.label(51, 518, "Blue   lab simultaneity", 15);
        canvas.label(350, 462, "Rest length", 15);
        canvas.label(350, 504, "Lab length", 15, mint);
        canvas.box({472, 466}, {float(centimetres) * .94f, 12}, muted);
        canvas.box({472, 508}, {float(length) * 94, 12}, mint);

        canvas.showDetails();
        canvas.label(734, 123, "Moving clock", 22, mint);
        canvas.label(734, 167, "Velocity       " + number(beta) + " c");
        canvas.label(734, 203, "Gamma        " + number(gamma, 4));
        canvas.label(734, 239, "Lab time      " + number(nanoseconds) + " ns");
        canvas.label(734, 275, "Proper time  " + number(moving.time * 1e9) + " ns");
        canvas.label(734, 311, "L0                 " + number(centimetres / 100.) + " m");
        canvas.label(734, 347, "L                   " + number(length, 3) + " m");
        canvas.label(734, 399, proton ? "PROTON   /   MeV" : "ELECTRON   /   MeV", 15, gold);
        const double mev = 1e6 * electronVolt;
        canvas.label(734, 436, "Kinetic      " + number(energy.kinetic / mev, 5));
        canvas.label(734, 470, "Total         " + number(energy.total / mev, 5));
        canvas.label(734, 504, "p c             " + number(energy.momentum * c / mev, 5));
        canvas.formula("tau = t / gamma      L = L0 / gamma",
                       number(nanoseconds, 3) + " ns / " + number(gamma, 4) + " = " +
                           number(moving.time * 1e9, 3) + " ns");
    }
};
} // namespace

int run_relativity_demo(sf::RenderWindow& window, std::string_view topic) {
    return lab::run<Relativity>(window, topic, majorana::study::relativity, "Special relativity",
                                "Left / Right   v      Up / Down   L0      M   particle");
}
