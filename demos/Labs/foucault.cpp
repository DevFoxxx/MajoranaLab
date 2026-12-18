#include "Lab.hpp"
#include "dynamics/Foucault.hpp"

namespace {
using namespace lab;
using majorana::dynamics::FoucaultPendulum;
using std::numbers::pi;

struct Foucault {
    double latitude = 48.86, length = 67, fraction = .05, time = 0;
    bool hours = true;

    void preset(int i) {
        *this = Foucault{};
        if (i == 1)
            latitude = 0;
        if (i == 2)
            latitude = -45;
    }

    void key(sf::Keyboard::Key k) {
        using K = sf::Keyboard;
        if (k == K::T) {
            hours = !hours;
            return;
        }
        const int dx = (k == K::Right) - (k == K::Left);
        const int dy = (k == K::Up) - (k == K::Down);
        if (dx)
            latitude = std::clamp(5 * (std::round(latitude / 5) + dx), -90., 90.);
        if (dy)
            length = std::clamp(length + dy, 5., 100.);
        if (k == K::A)
            fraction = fraction == .05 ? .08 : fraction == .08 ? .02 : .05;
        if (dx || dy || k == K::A)
            time = 0;
    }

    void draw(Canvas& c, double dt) {
        const double amplitude = length * fraction;
        FoucaultPendulum bob(length, latitude * pi / 180, amplitude);
        time += dt * (hours ? 3600 : 4);
        const double rate = bob.precessionRate(), angle = rate * time;
        const double perHour = rate * 3600 * 180 / pi;
        const Point centre{349, 318};
        auto radial = [](double a, float r) {
            return Point{float(r * std::cos(a)), float(-r * std::sin(a))};
        };

        c.label(34, 96, "Floor view", 17, mint);
        c.label(513, 96, hours ? "Axis    /    1 h/s" : "Bob    /    4 s/s", 16, gold);
        c.ring(centre, 172, ui::border);
        c.ring(centre, 82, ui::border);
        c.line({177, 318}, {521, 318}, ui::border);
        c.line({349, 146}, {349, 490}, ui::border);
        for (int i = 0; i < 72; ++i) {
            const double a = i * pi / 36;
            c.line(centre + radial(a, i % 6 == 0 ? 154 : 165), centre + radial(a, 172), muted);
        }
        c.label(342, 115, "N");
        c.label(342, 495, "S");
        c.label(145, 307, "W");
        c.label(535, 307, "E");
        const float reach = 150 * fraction / .08;
        // The slow view samples the orientation, never an aliased fast oscillation.
        if (hours) {
            for (int i = 48; i > 0; --i) {
                double past = time - i * 900;
                if (past < 0)
                    continue;
                Point axis = radial(rate * past, reach);
                c.line(centre - axis, centre + axis, Color(78, 225, 199, 170 - 3 * i));
                c.dot(centre + radial(rate * past, 144), 2.2f, Color(255, 190, 92, 245 - 4 * i));
            }
        }
        Point axis = radial(angle, reach);
        c.line(centre - axis, centre + axis, mint);
        c.dot(centre, 4, mint);
        c.dot(centre - axis, 4, mint);
        c.dot(centre + axis, 5, gold);
        const auto pos = bob.position(time);
        if (!hours) {
            Point ball = centre + Point(float(pos.x), float(-pos.y)) * float(reach / amplitude);
            c.dot(ball, 10, Color::White);
            c.dot(ball, 6, blue);
        }
        c.label(34, 529,
                hours ? "Faint axes every 15 min    /    gold marks the turning direction"
                      : "White bob    /    gold marks the rotating reference axis",
                15);

        c.showDetails();
        c.label(734, 122, hours ? "Axis precession" : "Individual swings", 22, mint);
        c.label(734, 166, "Latitude      " + number(latitude) + "°");
        c.label(734, 200, "Length        " + number(length, 0) + " m");
        c.label(734, 234, "Offset A      " + number(amplitude) + " m");
        c.label(734, 268, "Period T      " + number(bob.swingPeriod()) + " s");
        c.label(734, 318, "FLOOR FRAME     /     g = 9.81 m/s²", 15, gold);
        c.label(734, 352,
                "Elapsed     " + (hours ? number(time / 3600) + " h" : number(time) + " s"));
        c.label(734, 386, "Rotation    " + number(std::fmod(angle * 180 / pi, 360.)) + "°");
        c.label(734, 420,
                rate == 0 ? "No drift at the equator"
                          : "Full turn    " + number(360 / std::abs(perHour)) + " h",
                17, mint);
        if (hours) {
            c.label(734, 482,
                    latitude == 0 ? "Stationary axis"
                    : rate < 0    ? "Clockwise"
                                  : "Counterclockwise",
                    18, gold);
        } else {
            c.label(734, 466, "East        " + number(pos.x, 3) + " m");
            c.label(734, 498, "North     " + number(pos.y, 3) + " m");
        }
        c.formula("Ωp = −ΩEarth sin φ",
                  "−15.041°/h × sin(" + number(latitude) + "°) = " + number(perHour, 3) + "°/h");
    }
};
} // namespace

int run_foucault_demo(sf::RenderWindow& window, std::string_view topic) {
    return lab::run<Foucault>(
        window, topic, majorana::study::foucault, "Foucault's pendulum",
        "← →   Latitude     ↑ ↓   Length     A   Offset     T   Hours / swings");
}
