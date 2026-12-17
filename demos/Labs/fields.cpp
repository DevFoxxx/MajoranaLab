#include "electromagnetism/Fields.hpp"
#include "Lab.hpp"
using namespace lab;
using namespace majorana;

struct Fields {
    bool wires = false;
    int sign = -1;
    int spacing = 15;
    double phase = 0;
    void key(sf::Keyboard::Key k) {
        if (k == sf::Keyboard::M)
            wires = !wires;
        if (k == sf::Keyboard::S)
            sign = -sign;
        if (k == sf::Keyboard::Left)
            spacing = std::max(6, spacing - 1);
        if (k == sf::Keyboard::Right)
            spacing = std::min(24, spacing + 1);
    }
    Vec2 field(Vec2 p) const {
        Vec2 offset{spacing / 100., 0};
        if (wires)
            return em::wireField(1, p + offset) + em::wireField(sign, p - offset);
        return em::electricField(1e-9, p + offset) + em::electricField(sign * 1e-9, p - offset);
    }
    void draw(Canvas &canvas, double dt) {
        phase = std::fmod(phase + dt * .65, 2 * em::pi);
        for (int x = -30; x <= 30; x += 3)
            for (int y = -18; y <= 18; y += 3) {
                if (std::hypot(std::abs(x) - spacing, y) < 3)
                    continue;
                Vec2 f = field({x / 100., y / 100.});
                double mag = f.magnitude();
                if (mag < 1e-16)
                    continue;
                Point u(f.x / mag, -f.y / mag), v(-u.y, u.x), p(350 + x * 10, 320 - y * 10);
                auto tip = p + u * 10.f;
                auto color = mag > (wires ? 2e-6 : 400) ? mint : muted;
                canvas.line(p - u * 10.f, tip, color);
                for (float side : {-1.f, 1.f})
                    canvas.line(tip, tip - u * 6.f + v * (3.f * side), color);
            }
        for (int side : {-1, 1}) {
            int polarity = side < 0 ? 1 : sign;
            Point p(350 + side * spacing * 10, 320);
            canvas.dot(p, 19, polarity > 0 ? gold : blue);
            canvas.label(p.x - 8, p.y - 15,
                         wires ? (polarity > 0 ? "o" : "x") : (polarity > 0 ? "+" : "-"), 21, ink);
        }
        Vec2 probe{.26 * std::cos(phase), .15 * std::sin(phase)};
        auto f = field(probe);
        canvas.dot({float(350 + 1000 * probe.x), float(320 - 1000 * probe.y)}, 7, sf::Color::White);
        canvas.label(43, 96, "Unit arrows    /    white probe", 16);
        canvas.label(43, 530,
                     wires ? "o  current out of page      x  into page"
                           : "+  positive charge      -  negative charge",
                     16);
        canvas.showDetails();
        canvas.label(734, 125, wires ? "Straight wires" : "Point charges", 22, mint);
        canvas.label(734, 178, wires ? "Left     +1 A" : "Left     +1 nC");
        canvas.label(734, 214,
                     std::string("Right   ") + (sign > 0 ? "+1" : "-1") + (wires ? " A" : " nC"));
        canvas.label(734, 250, "Separation   " + std::to_string(2 * spacing) + " cm");
        canvas.label(734, 310, "PROBE READING", 16, gold);
        auto reading = [&](double value) {
            return number(value * (wires ? 1e6 : 1)) + (wires ? " uT" : " V/m");
        };
        canvas.label(734, 350, "x     " + reading(f.x));
        canvas.label(734, 386, "y     " + reading(f.y));
        canvas.label(734, 422, std::string(wires ? "|B|   " : "|E|   ") + reading(f.magnitude()));
        canvas.label(734, 484, wires ? "B = mu0 I / (2 pi r)" : "E = k q / r^2", 18, mint);
    }
};
int main() {
    return run<Fields>(study::fields, "Static fields",
                       "M   charge / wire     S   flip right     Left / Right   spacing");
}
