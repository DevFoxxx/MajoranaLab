#include "Lab.hpp"
#include "gravity/Orbit.hpp"
#include <deque>
using namespace lab;
using namespace majorana::gravity;
struct Orbits {
    double eccentricity = 0.25, time = 0;
    bool third = false;
    std::vector<Body> bodies;
    std::deque<std::vector<Point>> trail;
    Orbits() { reset(); }
    void reset() {
        time = 0;
        trail.clear();
        // G = 1, inner semi-major axis = 1. Start at periapsis.
        double r = 1 - eccentricity;
        bodies = {{1, {0, 0}, {}}, {0.001, {r, 0}, {0, visViva(1.001, r, 1)}}};
        if (third)
            bodies.push_back({0.005, {-2.15, 0}, {0, -circularSpeed(1.005, 2.15)}});
        majorana::Vec2 momentum{};
        double mass = 0;
        for (auto &b : bodies) {
            mass += b.mass;
            momentum += b.velocity * b.mass;
        }
        for (auto &b : bodies)
            b.velocity -= momentum / mass;
    }
    void key(sf::Keyboard::Key k) {
        if (k == sf::Keyboard::N)
            third = !third;
        else if (k == sf::Keyboard::Left || k == sf::Keyboard::Right)
            eccentricity =
                std::clamp(eccentricity + (k == sf::Keyboard::Left ? -0.05 : 0.05), 0., 0.75);
        else
            return;
        reset();
    }
    void draw(Canvas &c, double dt) {
        constexpr double h = 0.002;
        if (dt > 0) {
            int steps = std::lround(dt / h);
            for (int i = 0; i < steps; i++)
                step(bodies, h, 1);
            time += steps * h;
            std::vector<Point> frame;
            for (auto &b : bodies)
                frame.emplace_back(353 + 98 * b.position.x, 320 - 98 * b.position.y);
            trail.push_back(frame);
            if (trail.size() > 650)
                trail.pop_front();
        }
        Color colors[] = {gold, mint, blue};
        for (size_t j = 0; j < bodies.size(); j++) {
            for (size_t i = 1; i < trail.size(); i++)
                c.line(trail[i - 1][j], trail[i][j], colors[j]);
            auto p = bodies[j].position;
            c.dot({float(353 + 98 * p.x), float(320 - 98 * p.y)}, j ? 6 : 13, colors[j]);
        }
        auto r = bodies[1].position - bodies[0].position;
        auto v = bodies[1].velocity - bodies[0].velocity;
        c.showDetails();
        c.label(734, 125, third ? "Three bodies" : "Kepler ellipse", 23, mint);
        c.label(734, 179, "G = 1    a(initial) = 1");
        c.label(734, 215, "Initial e      " + number(eccentricity));
        c.label(734, 251, "Time          " + number(time));
        c.label(734, 287, "Radius       " + number(r.magnitude(), 3));
        c.label(734, 323, "Speed        " + number(v.magnitude(), 3));
        c.label(734, 359, "Area rate   " + number(r.cross(v) / 2, 4));
        c.label(734, 395, "Energy       " + number(energy(bodies, 1), 7));
        c.label(734, 454, "T = 2 pi sqrt(a^3 / mu)", 18, gold);
        c.label(734, 492, "Two-body T = " + number(period(1.001, 1)));
    }
};
int main() {
    return run<Orbits>(majorana::study::orbits, "Orbital mechanics",
                       "Left / Right   initial eccentricity      N   toggle third body");
}
