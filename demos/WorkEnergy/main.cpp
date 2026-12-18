#include "../Labs/Lab.hpp"
#include "../Plot.hpp"
#include "dynamics/WorkTrack.hpp"

namespace {
using namespace lab;
struct Work {
    majorana::WorkTrack block;
    double force = 40, mu = .2, stiffness = 20, time = 0;
    bool friction = true, spring = false;
    std::vector<Point> kinetic, work, forces;
    void measure() {
        time = 0;
        block.startMeasurement();
        kinetic.clear();
        work.clear();
        forces.clear();
    }
    void reposition() {
        block.x = block.v = 0;
        measure();
    }
    void preset(int i) {
        *this = Work{};
        friction = i != 0;
        spring = i == 2;
        block.impulse(block.mass * 10);
    }
    void topic(std::string_view id) {
        if (id == "newton_second")
            friction = false;
        if (id == "newton_first") {
            friction = false;
            block.impulse(5 * block.mass);
        }
    }
    void key(sf::Event::KeyEvent event) {
        const int direction = event.shift ? -1 : 1;
        switch (event.code) {
        case sf::Keyboard::F:
            mu = std::clamp(mu + .05 * direction, 0., 1.);
            break;
        case sf::Keyboard::K:
            force = std::clamp(force + direction * 5, 5., 200.);
            break;
        case sf::Keyboard::M:
            block.mass = std::clamp(block.mass + .5 * direction, .5, 20.);
            measure();
            break;
        case sf::Keyboard::B:
            stiffness = std::clamp(stiffness + 5 * direction, 5., 150.);
            measure();
            break;
        case sf::Keyboard::T:
            friction = !friction;
            break;
        case sf::Keyboard::S:
            spring = !spring;
            measure();
            break;
        case sf::Keyboard::C:
            block.impulse(10 * block.mass * direction);
            break;
        default:
            break;
        }
    }
    void draw(Canvas& c, double dt) {
        using K = sf::Keyboard;
        const double applied = c.window.hasFocus()
                                   ? force * (K::isKeyPressed(K::Right) - K::isKeyPressed(K::Left))
                                   : 0;
        const double limit = friction ? mu * block.mass * 9.80665 : 0;
        const double k = spring ? stiffness : 0;
        block.advance(dt, applied, limit, k);
        time += dt;
        const double restoring = -k * block.x;
        const double drag = block.friction(applied + restoring, limit);
        const double net = applied + restoring + drag;
        const double potential = k * block.x * block.x / 2;
        const double delta = block.kinetic() - block.initialK;
        auto sample = [&](auto& series, double x, double y) {
            if (dt == 0 && !series.empty())
                return;
            if (series.size() == 600)
                series.erase(series.begin());
            series.push_back({float(x), float(y)});
        };
        sample(kinetic, time, delta);
        sample(work, time, block.netWork());
        sample(forces, block.x, net);
        const double span = std::max(5., std::ceil(std::abs(block.x) * 1.25));
        const float center = 350 + 240 * block.x / span;
        c.label(20, 96,
                "x = " + number(block.x) + " m     v = " + number(block.v) +
                    " m/s     t = " + number(time) + " s",
                18);
        c.line({110, 219}, {590, 219});
        for (int i = -1; i <= 1; ++i) {
            float x = 350 + 240 * i;
            c.line({x, 219}, {x, 226});
            c.fitted(number(span * i, 0) + " m", x - 18, 230, 92, 14, muted);
        }
        if (spring) {
            c.line({350, 149}, {350, 219}, blue);
            Point p{350, 197};
            for (int i = 1; i <= 32; ++i) {
                Point next{350 + (center - 350) * i / 32, 197.f + (i % 2 ? 7 : -7)};
                c.line(p, next, mint);
                p = next;
            }
        }
        c.box({center - 27, 177}, {54, 42}, blue);
        auto arrow = [&](double value, float y, Color color, double scale) {
            if (std::abs(value) < 1e-8)
                return;
            const float dx = std::copysign(std::clamp(std::abs(value) * scale, 8., 95.), value);
            const float tip = center + dx;
            c.line({center, y}, {tip, y}, color);
            for (float sign : {-1.f, 1.f})
                c.line({tip, y}, {tip - std::copysign(6.f, dx), y + 4 * sign}, color);
        };
        const double scale = 95 / std::max({force, std::abs(drag), std::abs(restoring)});
        arrow(applied, 151, gold, scale);
        arrow(drag, 165, {245, 125, 124}, scale);
        arrow(restoring, 197, mint, scale);
        arrow(block.v, 136, Color::White, 3);
        c.label(20, 261, "Applied  " + number(applied, 1) + " N", 15, gold);
        c.label(184, 261, "Friction  " + number(drag, 1) + " N", 15, {245, 125, 124});
        c.label(350, 261, "Spring  " + number(restoring, 1) + " N", 15, mint);
        c.label(528, 261, "White   velocity", 15, Color::White);
        const double maximum = std::max({1., block.kinetic(), potential, -block.frictionWork});
        auto bar = [&](float x, const std::string& name, double energy, Color color) {
            c.label(x, 295, name + "  " + number(energy, 1) + " J", 15, color);
            c.box({x, 323}, {float(192 * energy / maximum), 8}, color);
        };
        bar(20, "Kinetic", block.kinetic(), gold);
        bar(248, "Elastic", potential, mint);
        bar(472, "Dissipated", -block.frictionWork, muted);
        ui::plot(c.window, c.font, {15, 354, 330, 190}, "ΔK (gold)  /  net work (mint)", "s", "J",
                 {{kinetic, gold}, {work, mint}});
        ui::plot(c.window, c.font, {356, 354, 330, 190}, "Net force vs position", "m", "N",
                 {{forces, mint}});
        c.showDetails();
        c.label(734, 117, "Work and power", 22, mint);
        c.label(734, 158,
                "M   " + number(block.mass, 1) + " kg       K   " + number(force, 0) + " N");
        c.label(734, 189, "F    μ = " + number(mu) + (friction ? "   active" : "   off"));
        c.label(734, 220,
                "B    k = " + number(stiffness, 0) + " N/m" + (spring ? "   active" : "   off"));
        c.label(734, 260, "Applied work   " + number(block.appliedWork) + " J", 17, gold);
        c.label(734, 290, "Friction work   " + number(block.frictionWork) + " J");
        c.label(734, 320, "Spring work   " + number(block.springWork) + " J");
        c.label(734, 356, "Net force   " + number(net) + " N", 18, mint);
        c.label(734, 389, "Power   " + number(net * block.v) + " W");
        c.label(734, 420, "Wnet − ΔK    " + number(block.netWork() - delta, 7) + " J");
        c.label(734, 468, "Shift decreases a parameter.", 15);
        c.label(734, 497, "Mass or spring edits start a new trace.", 15);
        c.formula("Wnet = ∫ Fnet dx = ΔK      P = Fnet v",
                  number(block.netWork()) + " J = " + number(block.kinetic()) + " J − " +
                      number(block.initialK) + " J");
    }
};
} // namespace
int run_work_energy_demo(sf::RenderWindow& window, std::string_view topic) {
    return lab::run<Work>(
        window, topic, majorana::study::work, "Work–energy theorem",
        "Hold ← →   force     K M F B   adjust     C   kick     S   spring     T   friction");
}
