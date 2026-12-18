#include "fluids/Flow.hpp"
#include "Lab.hpp"
namespace {
using namespace lab;
using namespace majorana::fluids;
struct Flow {
    double throat = 0.6, rate = 0.004;
    double profileTime = 0, phase = 0, radius = .002, drop = 50, length = 1, eta = .001,
           density = 1000;
    int rings = 16;
    bool pipe = false;
    const majorana::study::Guide& guide() const {
        return pipe ? majorana::study::pipe : majorana::study::flow;
    }
    void topic(std::string_view id) { pipe = id == "viscosity"; }
    void preset(int i) {
        profileTime = phase = 0;
        if (pipe) {
            radius = i == 2 ? .006 : .002;
            eta = i == 1 ? .005 : .001;
            drop = 50;
            length = 1;
            rings = 16;
            density = 1000;
        } else {
            throat = i == 0 ? 1 : .5;
            rate = i == 2 ? .008 : .004;
            density = 1000;
        }
    }
    void profile(Canvas& c, double dt) {
        const double q = poiseuille(drop, radius, length, eta);
        const double estimate = integratedFlow(drop, radius, length, eta, rings);
        const double mean = speed(q, {radius, 0}), re = reynolds(density, mean, 2 * radius, eta);
        const bool valid = re < 2300;
        const double peak = 2 * mean;
        profileTime += dt;
        c.label(36, 105, "Axial velocity   /   fully developed profile", 20, mint);
        c.label(36, 144, "No slip     Tracers over L     Peak " + number(peak, 5) + " m/s", 16);
        c.box({50, 203}, {580, 232}, Color(26, 61, 103));
        for (int i = -10; i <= 10; ++i) {
            const double r = std::abs(i) / 10.0;
            const double ratio = pipeVelocity(drop, radius, length, eta, r * radius) / peak;
            const float y = 319 + 11.6f * i, tip = 80 + 510 * ratio;
            c.line({80, y}, {tip, y}, mint);
            if (i != -10 && i != 10) {
                c.line({tip - 6, y - 3}, {tip, y}, mint);
                c.line({tip - 6, y + 3}, {tip, y}, mint);
                c.dot({float(80 + 510 * std::fmod(profileTime * peak * ratio / length, 1.)), y},
                      2.5, gold);
            }
        }
        c.line({50, 203}, {630, 203});
        c.line({50, 435}, {630, 435});
        c.label(50, 455, "r / R = ±1 at the walls     u(0) = 2 Q / A", 16);
        c.label(50, 505,
                valid ? "Laminar estimate. Check entrance length."
                      : "Re ≥ 2300. Laminar prediction may fail.",
                18, gold);
        c.showDetails();
        c.label(734, 119, "Poiseuille flow", 22, mint);
        c.label(734, 162,
                "R   " + number(radius * 1000, 1) + " mm      L   " + number(length) + " m");
        c.label(734, 196,
                "ΔP   " + number(drop, 0) + " Pa     η   " + number(eta * 1000, 1) + " mPa·s");
        c.label(734, 230, "Density   " + number(density, 0) + " kg/m³");
        c.label(734, 264, "Mean   " + number(mean, 5) + " m/s");
        c.label(734, 298, "Re   " + number(re, 1), 18, valid ? mint : gold);
        c.label(734, 348, "Q   " + number(q * 1e6, 5) + " mL/s", 18, mint);
        c.label(734, 383, "Midpoint   " + number(estimate * 1e6, 5) + " mL/s");
        c.label(734, 418,
                std::to_string(rings) + " rings    error " + number(100 * (estimate / q - 1), 4) +
                    " %",
                16, gold);
        c.label(734, 469, "Arrows   radius / pressure drop", 15);
        c.label(734, 498, "V   viscosity     L   length     H   rings", 15);
        c.formula("Q = π R⁴ ΔP / (8 η L)", "Q = " + number(q * 1e6, 5) + " mL/s     ΔP / L = " +
                                               number(drop / length, 1) + " Pa/m");
    }
    void key(sf::Keyboard::Key k) {
        using K = sf::Keyboard;
        if (k == K::M) {
            pipe = !pipe;
            phase = 0;
            return;
        }
        if (k == K::D)
            density = density == 1000 ? 800 : density == 800 ? 1200 : 1000;
        if (pipe) {
            if (k == K::L)
                length = length == 1 ? 2 : length == 2 ? .5 : 1;
            if (k == K::H)
                rings = rings == 128 ? 4 : rings * 2;
            if (k == K::V)
                eta = eta == .001 ? .005 : eta == .005 ? .01 : .001;
            radius = std::clamp(radius + .0005 * ((k == K::Right) - (k == K::Left)), .0005, .006);
            drop = std::clamp(drop + 10 * ((k == K::Up) - (k == K::Down)), 10., 300.);
            return;
        }
        if (k == sf::Keyboard::Left || k == sf::Keyboard::Right)
            throat = std::clamp(throat + (k == sf::Keyboard::Left ? -0.05 : 0.05), 0.35, 1.);
        if (k == sf::Keyboard::Up || k == sf::Keyboard::Down)
            rate = std::clamp(rate + (k == sf::Keyboard::Up ? 0.0005 : -0.0005), 0.0005, 0.01);
    }
    void draw(Canvas& c, double dt) {
        if (pipe) {
            profile(c, dt);
            return;
        }
        Section inlet{0.05, 0}, neck{0.05 * throat, 0};
        double p = bernoulli(density, rate, inlet, neck, 150000);
        c.label(44, 125, "Inlet", 18, mint);
        c.label(312, 125, "Throat", 18, gold);
        c.label(552, 125, "Outlet", 18, mint);
        // Equal increments of swept volume give dx/dt proportional to 1/A.
        double volume[621] = {};
        float width[621];
        for (int i = 0; i <= 620; i++) {
            double t = std::clamp((std::abs(i - 310) - 65) / 140., 0., 1.);
            double r = throat + (1 - throat) * 0.5 * (1 - std::cos(t * std::numbers::pi));
            width[i] = 110 * r;
            if (i)
                volume[i] = volume[i - 1] + r * r;
            c.line({float(42 + i), 320 - width[i]}, {float(42 + i), 320 + width[i]},
                   Color(26, 61, 103));
            if (i)
                for (int side : {-1, 1})
                    c.line({float(41 + i), 320 + side * width[i - 1]},
                           {float(42 + i), 320 + side * width[i]}, mint);
        }
        phase = std::fmod(phase + dt * speed(rate, inlet) * 120 / volume[620], 1.);
        for (int i = 0; i < 34; i++) {
            double u = std::fmod(phase + i / 34., 1.) * volume[620];
            int x = std::lower_bound(volume, volume + 621, u) - volume;
            for (int j = -2; j <= 2; j++)
                c.dot({float(42 + x), 320 + width[x] * j * 0.36f}, 2.4, gold);
        }
        c.label(44, 475, "Ideal horizontal flow    /    ρ = " + number(density, 0) + " kg/m³");
        c.label(44, 510, "Re uses η = 1 mPa·s     Arrows   throat radius / flow", 16);
        c.formula("P₂ = P₁ + ρ (v₁² − v₂²) / 2", "P₂ = 150 − " + number((150000 - p) / 1000, 3) +
                                                     " = " + number(p / 1000, 3) + " kPa");
        c.showDetails();
        c.label(734, 125, "Venturi effect", 23, mint);
        c.label(734, 180, "Flow     " + number(rate * 1000) + " L/s");
        c.label(734, 218, "Radius ratio   " + number(throat));
        c.label(734, 256, "Inlet      " + number(speed(rate, inlet)) + " m/s");
        c.label(734, 294, "Throat   " + number(speed(rate, neck)) + " m/s");
        c.label(734, 332, "Inlet      150 kPa");
        c.label(734, 370, "Throat   " + number(p / 1000) + " kPa");
        c.label(734, 408,
                "Re    " + number(reynolds(density, speed(rate, neck), 2 * neck.radius, 0.001), 0));
        c.label(734, 480, "Q = Av     P + rho v^2/2 = C", 17, gold);
    }
};
} // namespace
int run_flow_demo(sf::RenderWindow& window, std::string_view topic) {
    return run<Flow>(window, topic, majorana::study::flow, "Fluid dynamics",
                     "M   Venturi / pipe     Arrows   parameters     D   density     V   viscosity "
                     "    L   length     H   rings");
}
