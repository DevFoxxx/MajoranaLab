#include "Lab.hpp"
#include "optics/Light.hpp"

namespace {
using namespace lab;
using majorana::optics::SlitIllumination;
using std::numbers::pi;

struct Young {
    int nm = 500, gap = 50, width = 5, phaseStep = 0;
    double distance = 1, cycles = 0;
    SlitIllumination light;

    void preset(int i) {
        *this = Young{};
        if (i == 1)
            phaseStep = 4;
        if (i == 2)
            light.coherent = false;
    }

    void key(sf::Keyboard::Key k) {
        using K = sf::Keyboard;
        nm = std::clamp(nm + 10 * ((k == K::Right) - (k == K::Left)), 400, 700);
        gap = std::clamp(gap + 5 * ((k == K::Up) - (k == K::Down)), 25, 75);
        width = std::clamp(width + (k == K::W) - (k == K::S), 1, 20);
        if (k == K::Num1)
            light.first = !light.first;
        if (k == K::Num2)
            light.second = !light.second;
        if (k == K::C)
            light.coherent = !light.coherent;
        if (k == K::F && light.coherent)
            phaseStep = (phaseStep + 1) % 8;
        if (k == K::L)
            distance = distance == 2 ? .5 : distance + .5;
    }

    void apparatus(Canvas& c) const {
        c.label(38, 94, "Wavefronts    /    schematic", 16, mint);
        c.label(450, 94, "On-axis amplitudes", 16);
        c.box({38, 130}, {366, 170}, Color(20, 36, 58));
        const double pitch = nm * .05;
        for (float x = 38 + pitch * std::fmod(cycles, 1.); x < 128; x += pitch)
            c.line({x, 130}, {x, 300}, Color(96, 130, 165));
        c.box({128, 130}, {7, 170}, muted);
        // Show only a few crests. The quantitative screen below uses SI distances.
        auto slit = [&](float y, double phase, Color color, bool open, const char* id) {
            c.label(17, y - 11, id, 15, open ? color : muted);
            if (!open)
                return;
            c.box({128, y - width}, {7, 2.f * width}, ink);
            c.dot({132, y}, 3, color);
            sf::VertexArray arc(sf::LineStrip);
            for (double r = pitch * (phase - std::floor(phase)); r < 330; r += pitch) {
                for (int i = 0; i <= 180; ++i) {
                    const double angle = (i - 90) * pi / 180;
                    Point p{float(135 + r * std::cos(angle)), float(y + r * std::sin(angle))};
                    if (p.x < 404 && p.y >= 130 && p.y < 300)
                        arc.append({p, color});
                    else if (arc.getVertexCount()) {
                        c.window.draw(arc);
                        arc.clear();
                    }
                }
                c.window.draw(arc);
                arc.clear();
            }
        };
        // A drifting phase illustrates averaging over independent sources.
        const double second = light.coherent ? cycles - light.phase / (2 * pi) : cycles * 1.5;
        slit(215 - gap, cycles, mint, light.first, "1");
        slit(215 + gap, second, gold, light.second, "2");
        const Point centre{552, 215};
        auto phasor = [](double turns) {
            return Point{float(37 * std::cos(2 * pi * turns)),
                         float(37 * std::sin(2 * pi * turns))};
        };
        Point a = light.first ? phasor(cycles) : Point{};
        Point b = light.second ? phasor(second) : Point{};
        c.ring(centre, 74, ui::border);
        c.ring(centre, 37, ui::border);
        c.line({470, 215}, {634, 215}, ui::border);
        c.line({552, 133}, {552, 297}, ui::border);
        c.dot(centre, 3, muted);
        c.line(centre, centre + a, mint);
        c.line(centre + a, centre + a + b, gold);
        if (light.first)
            c.dot(centre + a, 4, mint);
        c.dot(centre + a + b, 5, Color::White);
    }

    void draw(Canvas& c, double dt) {
        cycles = std::fmod(cycles + .6 * dt, 2.);
        light.phase = phaseStep * pi / 4;
        apparatus(c);
        auto intensity = [&](double y) {
            return majorana::optics::slitIntensity(nm * 1e-9, gap * 1e-6, std::atan(y / distance),
                                                   width * 1e-6, light);
        };
        c.label(38, 316, "Screen    /    I relative to the in-phase peak", 16, mint);
        c.label(447, 316, "White dot    field sum", 14);
        c.line({40, 505}, {660, 505});
        c.line({40, 415}, {660, 415}, ui::border);
        sf::VertexArray profile(sf::LineStrip, 621);
        sf::VertexArray screen(sf::TriangleStrip, 2 * 621);
        for (int i = 0; i <= 620; ++i) {
            const float value = intensity((i - 310) * .05 / 310);
            const float x = 40 + i;
            const Color brightness(255 * value, 190 * value, 92 * value);
            screen[2 * i] = {{x, 353}, brightness};
            screen[2 * i + 1] = {{x, 395}, brightness};
            profile[i] = {{x, 505 - 90 * value}, mint};
        }
        c.window.draw(screen);
        c.window.draw(profile);
        c.dot({350, float(505 - 90 * intensity(0))}, 4, gold);
        c.label(38, 518, "−50 mm", 15);
        c.label(344, 518, "0", 15);
        c.label(590, 518, "+50 mm", 15);
        c.showDetails();
        c.label(734, 122, light.coherent ? "Coherent light" : "Incoherent light", 22, mint);
        c.label(734, 172, std::string("1    ") + (light.first ? "Open" : "Closed"), 17, mint);
        c.label(892, 172, std::string("2    ") + (light.second ? "Open" : "Closed"), 17, gold);
        c.label(734, 216, "Wavelength    " + std::to_string(nm) + " nm");
        c.label(734, 250, "Separation     " + std::to_string(gap) + " µm");
        c.label(734, 284, "Slit width       " + std::to_string(width) + " µm");
        c.label(734, 318, "Screen            " + number(distance, 1) + " m");
        c.label(734, 352,
                light.coherent ? "Phase shift    " + std::to_string(phaseStep * 45) + "°"
                               : "Phase averaged");
        c.label(734, 406, "CENTRAL INTENSITY", 15, gold);
        c.label(734, 432, number(100 * intensity(0), 1) + " %", 26, Color::White);
        const bool pair = light.first && light.second && light.coherent;
        c.label(734, 490,
                pair ? "Pitch ≈ " + number(distance * nm / gap) + " mm" : "No interference fringes",
                17, mint);
        c.formula(pair ? "I(0) / Iref = (1 + cos φ) / 2" : "I(0) / Iref = open slits / 4",
                  (pair ? "(1 + cos " + std::to_string(phaseStep * 45) + "°) / 2"
                        : std::to_string(light.first + light.second) + " / 4") +
                      " = " + number(intensity(0), 4));
    }
};
} // namespace

int run_young_demo(sf::RenderWindow& window, std::string_view topic) {
    return lab::run<Young>(window, topic, majorana::study::young, "Young's double slit",
                           "1/2   Slits    C   Coherence    F   Phase    ← →   λ    ↑ ↓   Gap    "
                           "W/S   Width    L   Screen");
}
