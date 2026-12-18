#include "electromagnetism/Fields.hpp"
#include "Lab.hpp"
using namespace lab;
using namespace majorana;

struct Fields {
    bool wires = false, centered = false;
    int left = 1, right = -1, spacing = 15; // strength in nC or A, half separation in cm
    double phase = 0;

    void topic(std::string_view id) { wires = id == "magnetostatics"; }
    void preset(int index) {
        *this = Fields{};
        centered = true;
        if (index == 1)
            right = 1;
        if (index == 2) {
            wires = true;
            right = -2;
        }
    }

    void key(sf::Keyboard::Key k) {
        if (k == sf::Keyboard::M)
            wires = !wires;
        if (k == sf::Keyboard::S)
            right = -right;
        if (k == sf::Keyboard::C)
            centered = !centered;
        left = std::clamp(left + (k == sf::Keyboard::Q) - (k == sf::Keyboard::A), -5, 5);
        right = std::clamp(right + (k == sf::Keyboard::Up) - (k == sf::Keyboard::Down), -5, 5);
        spacing =
            std::clamp(spacing + (k == sf::Keyboard::Right) - (k == sf::Keyboard::Left), 6, 24);
    }

    Vec2 offset() const { return {spacing / 100., 0}; }
    Vec2 field(Vec2 p) const {
        if (wires)
            return em::wireField(left, p + offset()) + em::wireField(right, p - offset());
        return em::electricField(left * 1e-9, p + offset()) +
               em::electricField(right * 1e-9, p - offset());
    }

    static Point screen(Vec2 p) { return {float(350 + 1000 * p.x), float(320 - 1000 * p.y)}; }
    void draw(Canvas& canvas, double dt) {
        if (!centered)
            phase = std::fmod(phase + dt * .65, 2 * em::pi);
        double threshold = wires ? 2e-6 : 400;
        for (int x = -30; x <= 30; x += 3)
            for (int y = -18; y <= 18; y += 3) {
                if (std::hypot(std::abs(x) - spacing, y) < 3)
                    continue;
                Vec2 position{x / 100., y / 100.};
                Vec2 f = field(position);
                double mag = f.magnitude();
                if (mag < 1e-16)
                    continue;
                Point u(f.x / mag, -f.y / mag), v(-u.y, u.x), p = screen(position);
                auto tip = p + u * 10.f;
                auto color = mag > threshold ? mint : muted;
                canvas.line(p - u * 10.f, tip, color);
                for (float side : {-1.f, 1.f})
                    canvas.line(tip, tip - u * 6.f + v * (3.f * side), color);
            }
        for (int side : {-1, 1}) {
            int value = side < 0 ? left : right;
            Point p = screen(offset() * side);
            canvas.dot(p, 19, value == 0 ? muted : (value > 0 ? gold : blue));
            canvas.label(p.x - 8, p.y - 15,
                         value == 0 ? "0"
                         : wires    ? (value > 0 ? "o" : "x")
                                    : (value > 0 ? "+" : "-"),
                         21, ink);
        }
        Vec2 probe = centered ? Vec2{} : Vec2{.27 * std::cos(phase), .15 * std::sin(phase)};
        auto f = field(probe);
        canvas.dot(screen(probe), 7, sf::Color::White);
        canvas.label(36, 96, "Unit arrows    +x right    +y up", 15);
        canvas.label(421, 96, wires ? "Mint above 2 uT" : "Mint above 400 V/m", 15, mint);
        canvas.label(36, 526,
                     wires ? "o  current out of page     x  into page"
                           : "+  positive charge     -  negative charge",
                     15);
        // Compare an independent reconstruction with the analytical field.
        std::string check;
        if (wires) {
            double radius = offset().x * .5;
            for (int i = 0; i < 36; i++) {
                double a = i * em::pi / 18;
                canvas.dot(screen(-offset() + Vec2{std::cos(a), std::sin(a)} * radius), 1.5, gold);
            }
            double circulation =
                em::loopIntegral([&](Vec2 p) { return field(p); }, -offset(), radius, 12);
            check = "Loop / mu0   " + number(circulation / em::mu0, 5) + " A";
            canvas.formula("Integral B.dl = mu0 I (left loop)",
                           "12 samples   " + number(circulation * 1e6, 5) + " uT m   |   exact   " +
                               number(em::mu0 * left * 1e6, 5) + " uT m");
        } else {
            auto potential = [&](Vec2 p) {
                return em::potential(left * 1e-9, p + offset()) +
                       em::potential(right * 1e-9, p - offset());
            };
            auto approximation = em::electricFromPotential(potential, probe, 0.001);
            check = "V   " + number(potential(probe)) + " V";
            canvas.formula("E = -grad V   |   central difference, h = 1 mm",
                           "Estimated |E|   " + number(approximation.magnitude(), 3) +
                               " V/m   |   error   " + number((approximation - f).magnitude(), 4) +
                               " V/m");
        }

        canvas.showDetails();
        canvas.label(734, 123, wires ? "Straight wires" : "Point charges", 22, mint);
        auto units = wires ? " A" : " nC";
        canvas.label(734, 165,
                     "Left      " + std::to_string(left) + units + "     Right   " +
                         std::to_string(right) + units);
        canvas.label(734, 200, "Separation   " + std::to_string(2 * spacing) + " cm");
        canvas.label(734, 252, "WHITE PROBE   /   x, y", 15, gold);
        canvas.label(734, 280, number(probe.x * 100, 1) + ", " + number(probe.y * 100, 1) + " cm");
        auto reading = [&](double value) {
            return number(value * (wires ? 1e6 : 1), 3) + (wires ? " uT" : " V/m");
        };
        canvas.label(734, 318, "x     " + reading(f.x));
        canvas.label(734, 352, "y     " + reading(f.y));
        canvas.label(734, 386, std::string(wires ? "|B|   " : "|E|   ") + reading(f.magnitude()),
                     17, mint);
        canvas.label(734, 434, check, 16);
        canvas.label(734, 484, wires ? "B = mu0 I / (2 pi r)" : "E = k q / r^2", 18, gold);
    }
};
int run_fields_demo(sf::RenderWindow& window, std::string_view topic) {
    return lab::run<Fields>(window, topic, study::fields, "Static fields",
                            "M mode  S flip  C center  Q/A left  Up/Dn right  L/R gap");
}
