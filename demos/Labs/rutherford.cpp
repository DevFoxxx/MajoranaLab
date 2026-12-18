#include "Lab.hpp"
#include "modern/Relativity.hpp"
#include "modern/Rutherford.hpp"
#include <array>

namespace {
using namespace lab;
using majorana::Vec2;
using majorana::modern::RutherfordOrbit;
using std::numbers::pi;
constexpr double MeV = 1e6 * majorana::modern::electronVolt;
constexpr double fm = 1e-15;

struct Rutherford {
    struct Target {
        int z;
        const char* name;
    };
    static constexpr std::array<Target, 3> targets{{{79, "Gold"}, {47, "Silver"}, {26, "Iron"}}};
    int target = 0, impact = 30;
    double energy = 5, progress = 0;

    void preset(int i) {
        *this = Rutherford{};
        if (i == 1)
            impact = 0;
        if (i == 2)
            impact = 90;
    }

    void key(sf::Keyboard::Key k) {
        using K = sf::Keyboard;
        int dx = (k == K::Right) - (k == K::Left);
        int dy = (k == K::Up) - (k == K::Down);
        if (k == K::Z)
            target = (target + 1) % targets.size();
        impact = std::clamp(impact + 5 * dx, -100, 100);
        energy = std::clamp(energy + .5 * dy, 3., 6.);
        if (dx || dy || k == K::Z)
            progress = 0;
        if (k == K::C)
            progress = .5;
    }

    void draw(Canvas& c, double dt) {
        const auto [z, element] = targets[target];
        RutherfordOrbit orbit(z, energy * MeV, impact * fm);
        const double limit = orbit.anomalyAtRadius(200 * fm);
        progress = std::fmod(progress + dt / 6, 1.);
        const auto particle = orbit.atTime((2 * progress - 1) * orbit.atAnomaly(limit).time);
        const double theta = orbit.deflection();
        const double kinetic =
            .5 * RutherfordOrbit::alphaMass * particle.velocity.magnitudeSquared() / MeV;
        const double potential =
            2 * majorana::em::elementaryCharge *
            majorana::em::potential(z * majorana::em::elementaryCharge, particle.position) / MeV;
        c.label(34, 96, "Single α track    /    rings every 50 fm", 17, mint);
        c.label(511, 96, "Fixed nucleus", 16);
        const Point centre{350, 321};
        constexpr float scale = .8f; // logical pixels per fm, with space for the velocity vector
        const auto offset = [](Vec2 v) { return Point{float(v.x), float(-v.y)}; };
        const auto at = [&](Vec2 r) { return centre + offset(r / fm) * scale; };
        for (int i = 1; i <= 4; ++i)
            c.ring(centre, 50 * scale * i, Color(37, 61, 93));
        c.line({51, 321}, {649, 321}, ui::border);
        c.line({350, 140}, {350, 501}, ui::border);

        // Both asymptotes pass through the centre of the hyperbola (-a, b).
        const double a = orbit.semiAxis();
        const Point vertex = at({-a, impact * fm});
        const Point outgoing = offset({std::cos(theta), std::sin(theta)});
        for (float d = 0; d < 380; d += 11) {
            if (vertex.x - d > 57)
                c.line(vertex - Point(d, 0), vertex - Point(d + 5, 0), muted);
            Point p = vertex + outgoing * d;
            if (p.y > 136 && p.y < 504 && p.x > 54 && p.x < 646)
                c.line(p, p + outgoing * 5.f, muted);
        }
        if (impact) {
            c.line({76, 321}, {76, vertex.y}, gold);
            c.line({70, vertex.y}, {82, vertex.y}, gold);
            c.line({70, 321}, {82, 321}, gold);
            c.label(54, (321 + vertex.y) / 2 - 11, "b", 16, gold);
        }
        sf::VertexArray path(sf::LineStrip, 301);
        for (int i = 0; i <= 300; ++i) {
            auto state = orbit.atAnomaly(limit * (i / 150. - 1));
            path[i] = {at(state.position), state.time <= particle.time ? mint : blue};
        }
        c.window.draw(path);
        const float radius = std::min(11.f, float(orbit.closestApproach() / fm * scale - 6));
        c.dot(centre, radius, gold);
        c.line(centre - Point(radius / 2, 0), centre + Point(radius / 2, 0), ink);
        c.line(centre - Point(0, radius / 2), centre + Point(0, radius / 2), ink);
        c.ring(at(orbit.atAnomaly(0).position), 5, mint);
        const Point ball = at(particle.position);
        const Point arrow = offset(particle.velocity / 1e7) * 20.f;
        const Point normal(-arrow.y, arrow.x);
        c.line(ball, ball + arrow, Color::White);
        for (float sign : {-1.f, 1.f})
            c.line(ball + arrow, ball + arrow * .72f + normal * (.16f * sign), Color::White);
        c.dot(ball, 5, Color::White);
        c.label(
            34, 527,
            "White    α and velocity      Mint ring    closest approach      Blue    prediction",
            14);

        c.showDetails();
        c.label(734, 122, std::string(element) + "     Z = " + std::to_string(z), 22, mint);
        c.label(734, 169, "Impact b         " + std::to_string(impact) + " fm");
        c.label(734, 203, "Energy E         " + number(energy, 1) + " MeV");
        c.label(734, 237, "Closest r         " + number(orbit.closestApproach() / fm) + " fm");
        c.label(734, 277, "Deflection      " + number(theta * 180 / pi) + "°", 19, gold);
        c.label(734, 336, "ENERGY BALANCE    /    MeV", 15, mint);
        c.box({734, 378}, {300, 10}, gold);
        c.box({734, 378}, {float(300 * kinetic / energy), 10}, mint);
        c.label(734, 404, "K   " + number(kinetic, 3), 16, mint);
        c.label(885, 404, "U   " + number(potential, 3), 16, gold);
        c.label(734, 444, "K + U     " + number(kinetic + potential, 5) + " MeV");
        c.label(734, 488, "t = " + number(particle.time * 1e21) + " zs from closest pass", 15);
        c.formula("|θ| = 2 atan2(a, |b|)     a = k Z e² / E",
                  "2 atan2(" + number(a / fm) + ", " + std::to_string(std::abs(impact)) +
                      ") = " + number(std::abs(theta) * 180 / pi) + "°");
    }
};
} // namespace

int run_rutherford_demo(sf::RenderWindow& window, std::string_view topic) {
    return lab::run<Rutherford>(
        window, topic, majorana::study::rutherford, "Rutherford scattering",
        "← →   Impact b     ↑ ↓   Energy     Z   Target     C   Closest pass");
}
