#include "Lab.hpp"
#include "../Plot.hpp"
#include "gravity/Orbit.hpp"
#include <array>
#include <deque>
#include <string_view>

using namespace lab;
using namespace majorana::gravity;
using majorana::Vec2;

namespace {
constexpr double au = 149597870700., day = 86400.;
constexpr double sun = 1.98847e30, earth = 5.9722e24;
constexpr int resolutions[] = {1024, 4096, 16384};
constexpr double planets[] = {1., 30., 318.};

std::string scientific(double value) {
    std::ostringstream s;
    s << std::scientific << std::setprecision(2) << value;
    return s.str();
}

struct Orbits {
    double eccentricity = .25, semiAxis = 1., stellarMass = 1.;
    int planet = 0, resolution = 1;
    bool third = false, closeEncounter = false;
    double initialEnergy{}, initialAngular{}, mu{}, cycle{}, time = 0, remainder = 0;
    std::vector<Body> bodies;
    std::deque<std::array<Vec2, 2>> trail;
    std::vector<Point> samples, reference;

    Orbits() { reset(); }
    void reset() {
        time = remainder = 0;
        closeEncounter = false;
        trail.clear();
        samples.clear();
        reference.clear();
        double a = semiAxis * au, central = stellarMass * sun, inner = planets[planet] * earth;
        double r = a * (1 - eccentricity);
        mu = G * (central + inner);
        cycle = period(mu, a);
        bodies = {{central, {}, {}}, {inner, {r, 0}, {0, visViva(mu, r, a)}}};
        if (third) {
            double outer = .005 * central;
            bodies.push_back(
                {outer, {-2.15 * a, 0}, {0, -circularSpeed(G * (central + outer), 2.15 * a)}});
        }
        // Remove the barycentric translation. All integration and diagnostics use SI.
        Vec2 moment{}, momentum{};
        double total = 0;
        for (const auto& b : bodies) {
            total += b.mass;
            moment += b.position * b.mass;
            momentum += b.velocity * b.mass;
        }
        for (auto& b : bodies) {
            b.position -= moment / total;
            b.velocity -= momentum / total;
        }
        initialEnergy = energy(bodies);
        initialAngular = angularMomentum(bodies);
        sample();
    }
    void topic(std::string_view id) {
        if (id == "nbody")
            preset(2);
    }
    void preset(int index) {
        stellarMass = 1;
        resolution = 1;
        planet = index == 2 ? 2 : 0;
        third = index == 2;
        eccentricity = index == 0 ? .0167 : index == 1 ? .7 : .25;
        semiAxis = index == 1 ? 1.5 : 1.;
        reset();
    }
    void key(sf::Keyboard::Key k) {
        switch (k) {
        case sf::Keyboard::Left:
            eccentricity = std::max(0., eccentricity - .05);
            break;
        case sf::Keyboard::Right:
            eccentricity = std::min(.75, eccentricity + .05);
            break;
        case sf::Keyboard::Up:
            semiAxis = std::min(3., semiAxis + .1);
            break;
        case sf::Keyboard::Down:
            semiAxis = std::max(.4, semiAxis - .1);
            break;
        case sf::Keyboard::M:
            stellarMass = stellarMass >= 2 ? .5 : stellarMass + .25;
            break;
        case sf::Keyboard::B:
            planet = (planet + 1) % 3;
            break;
        case sf::Keyboard::N:
            third = !third;
            break;
        case sf::Keyboard::H:
            resolution = (resolution + 1) % 3;
            break;
        default:
            return;
        }
        reset();
    }
    void sample() {
        auto r = bodies[1].position - bodies[0].position;
        auto predicted = keplerPosition(mu, semiAxis * au, eccentricity, time);
        samples.emplace_back(time / day, r.magnitude() / au);
        reference.emplace_back(time / day, predicted.magnitude() / au);
        if (samples.size() > 257) {
            samples.erase(samples.begin());
            reference.erase(reference.begin());
        }
        trail.push_back({r, third ? bodies[2].position - bodies[0].position : Vec2{}});
        if (trail.size() > 769)
            trail.pop_front();
    }
    void advance(double dt) {
        if (closeEncounter || dt <= 0)
            return;
        // Carry fractional steps from frame to frame. Record 256 points per orbit.
        const int steps = resolutions[resolution];
        const double h = cycle / steps;
        remainder += dt * cycle / 8;
        while (remainder >= h) {
            // No softening. Stop before a close encounter invalidates the fixed step.
            for (size_t i = 1; i < bodies.size(); ++i)
                for (size_t j = 0; j < i; ++j)
                    if (bodies[i].position.distanceTo(bodies[j].position) < .08 * semiAxis * au) {
                        closeEncounter = true;
                        return;
                    }
            step(bodies, h);
            time += h;
            remainder -= h;
            if (std::llround(time / h) % (steps / 256) == 0)
                sample();
        }
    }
    void draw(Canvas& c, double dt) {
        advance(dt);
        Vec2 r = bodies[1].position - bodies[0].position;
        Vec2 v = bodies[1].velocity - bodies[0].velocity;
        double speed = v.magnitude();
        double separation = r.magnitude();
        auto predicted = keplerPosition(mu, semiAxis * au, eccentricity, time);
        double extent = semiAxis * au * (third ? 2.45 : 1.12 + eccentricity);
        for (auto& frame : trail)
            for (auto p : frame)
                extent = std::max(extent, 1.05 * p.magnitude());
        auto project = [&](Vec2 p) {
            return Point(188 + 145 * p.x / extent, 305 - 145 * p.y / extent);
        };
        c.label(27, 98, "STAR FRAME   /   x, y", 15, gold);
        c.line({33, 305}, {343, 305}, Color(55, 74, 98));
        c.line({188, 150}, {188, 459}, Color(55, 74, 98));
        c.label(342, 301, "x", 13);
        c.label(183, 125, "y", 13);
        for (size_t i = 1; i < trail.size(); ++i)
            for (int j = 0; j <= (third ? 1 : 0); ++j)
                c.line(project(trail[i - 1][j]), project(trail[i][j]), j ? blue : mint);
        c.dot(project({}), 10, gold);
        if (third)
            c.dot(project(bodies[2].position - bodies[0].position), 5, blue);
        auto p = project(r);
        c.dot(project(predicted), 7, sf::Color::White);
        c.dot(p, 5, mint);
        Point d(v.x / speed, -v.y / speed);
        auto tip = p + d * 26.f;
        c.line(p, tip, mint);
        for (float side : {-1.f, 1.f})
            c.line(tip, tip - d * 7.f + Point(-d.y, d.x) * (3.f * side), mint);

        if (samples.size() > 1)
            ui::plot(c.window, c.font, {371, 105, 302, 215}, "Separation", "days", "AU",
                     {{reference, sf::Color::White}, {samples, mint}});
        c.label(381, 337, "White   Kepler reference", 16, sf::Color::White);
        c.label(381, 365, "Mint     Verlet + v direction", 16, mint);
        c.label(381, 393, third ? "Blue     0.005 M at 2.15 a (t=0)" : "No external perturbation",
                14, third ? Color(120, 174, 255) : muted);
        c.label(381, 435, "|r - rK|  " + scientific(r.distanceTo(predicted) / au) + " AU", 16);
        c.label(381, 463, third ? "Includes third-body effects" : "Two-body numerical error", 15);
        c.label(30, 492, "8 s per reference orbit", 14);
        c.label(30, 520,
                closeEncounter
                    ? "Close encounter. Reset or change parameters."
                    : "L/R  eccentricity    U/D  semi-major axis    |    edits restart orbit",
                15, gold);

        c.showDetails();
        c.label(734, 119, third ? "Perturbed orbit" : "Kepler ellipse", 22, mint);
        c.label(734, 161,
                "M   " + number(stellarMass) + " Sun   m   " + number(planets[planet], 0) +
                    " Earth",
                16);
        c.label(734, 192, "a   " + number(semiAxis) + " AU     e   " + number(eccentricity, 4), 16);
        c.label(734, 223, "T (pair)   " + number(cycle / day, 1) + " d", 16);
        c.label(734, 254,
                "t   " + number(time / day, 1) + " d    h = T/" +
                    std::to_string(resolutions[resolution]),
                16);
        c.label(734, 293, "r    " + number(separation / au, 4) + " AU", 17, mint);
        c.label(734, 322, "v    " + number(speed / 1000, 3) + " km/s", 17, mint);
        c.label(734, 351, "dA/dt   " + scientific(std::abs(r.cross(v)) / 2) + " m^2/s", 16);
        const double total = energy(bodies);
        c.label(734, 398, "E    " + scientific(total) + " J", 16, gold);
        c.label(734, 431,
                "|dE/E0|   " + scientific(std::abs((total - initialEnergy) / initialEnergy)), 16);
        c.label(734, 464,
                "|dL/L0|    " + scientific(std::abs((angularMomentum(bodies) - initialAngular) /
                                                    initialAngular)),
                16);
        c.label(734, 501, "Barycentric totals   /   SI", 14);
        c.formula("T = 2 pi sqrt(a^3 / (G (M + m)))",
                  "T = " + number(cycle / day, 2) + " d    mu = " + scientific(mu) + " m^3/s^2");
    }
};
} // namespace

int run_orbits_demo(sf::RenderWindow& window, std::string_view topic) {
    return lab::run<Orbits>(window, topic, majorana::study::orbits, "Orbital mechanics",
                            "Arrows e/a    M star    B planet    N third body    H step");
}
