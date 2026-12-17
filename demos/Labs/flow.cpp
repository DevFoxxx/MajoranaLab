#include "fluids/Flow.hpp"
#include "Lab.hpp"
using namespace lab;
using namespace majorana::fluids;
struct Flow {
    double throat = 0.6, rate = 0.004;
    double phase = 0;
    void key(sf::Keyboard::Key k) {
        if (k == sf::Keyboard::Left || k == sf::Keyboard::Right)
            throat = std::clamp(throat + (k == sf::Keyboard::Left ? -0.05 : 0.05), 0.35, 1.);
        if (k == sf::Keyboard::Up || k == sf::Keyboard::Down)
            rate = std::clamp(rate + (k == sf::Keyboard::Up ? 0.0005 : -0.0005), 0.0005, 0.01);
    }
    void draw(Canvas &c, double dt) {
        Section inlet{0.05, 0}, neck{0.05 * throat, 0};
        double p = bernoulli(1000, rate, inlet, neck, 150000);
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
        c.label(44, 485, "Water    /    horizontal pipe    /    ideal flow");
        c.showDetails();
        c.label(734, 125, "Venturi effect", 23, mint);
        c.label(734, 180, "Flow     " + number(rate * 1000) + " L/s");
        c.label(734, 218, "Radius ratio   " + number(throat));
        c.label(734, 256, "Inlet      " + number(speed(rate, inlet)) + " m/s");
        c.label(734, 294, "Throat   " + number(speed(rate, neck)) + " m/s");
        c.label(734, 332, "Inlet      150 kPa");
        c.label(734, 370, "Throat   " + number(p / 1000) + " kPa");
        c.label(734, 408,
                "Re    " + number(reynolds(1000, speed(rate, neck), 2 * neck.radius, 0.001), 0));
        c.label(734, 480, "Q = Av     P + rho v^2/2 = C", 17, gold);
    }
};
int main() {
    return run<Flow>(majorana::study::flow, "Fluid dynamics",
                     "Left / Right   throat radius      Up / Down   flow rate");
}
