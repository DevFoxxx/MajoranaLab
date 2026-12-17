#include "Lab.hpp"
#include "electromagnetism/Fields.hpp"
using namespace lab;
using namespace majorana;

struct Maxwell {
    int mhz = 300, amplitude = 60, direction = 1;
    double time = 0;
    void key(sf::Keyboard::Key k) {
        if (k == sf::Keyboard::D)
            direction = -direction;
        if (k == sf::Keyboard::Up)
            amplitude = std::min(100, amplitude + 5);
        if (k == sf::Keyboard::Down)
            amplitude = std::max(5, amplitude - 5);
        if (k == sf::Keyboard::Right)
            mhz = std::min(600, mhz + 25);
        if (k == sf::Keyboard::Left)
            mhz = std::max(100, mhz - 25);
    }
    void draw(Canvas &canvas, double dt) {
        time += dt * 1e-9;
        em::PlaneWave wave(amplitude, mhz * 1e6, direction);
        canvas.label(40, 100, "Electric field   Ey   /   V/m", 17, mint);
        canvas.label(40, 311, "Magnetic field   Bz   /   nT", 17, gold);
        for (int x = 0; x <= 600; x += 100) {
            canvas.line({40.f + x, 135}, {40.f + x, 500}, Color(40, 60, 88));
            canvas.label(36 + x, 510, number(x / 200., 1), 14);
        }
        canvas.label(660, 510, "m", 14);
        for (bool magnetic : {false, true}) {
            float axis = magnetic ? 415 : 210;
            canvas.line({40, axis}, {640, axis});
            auto point = [&](int i) {
                double x = i / 200.;
                double value = magnetic ? wave.magnetic(x, time) * em::c : wave.electric(x, time);
                return Point(40 + i, axis - .75 * value);
            };
            for (int i = 1; i <= 600; i++)
                canvas.line(point(i - 1), point(i), magnetic ? gold : mint);
            canvas.dot(point(300), 6, sf::Color::White);
        }
        canvas.showDetails();
        canvas.label(734, 125, direction > 0 ? "Wave toward +x" : "Wave toward -x", 22, mint);
        canvas.label(734, 177, "Frequency    " + std::to_string(mhz) + " MHz");
        canvas.label(734, 212, "Wavelength  " + number(wave.wavelength(), 3) + " m");
        canvas.label(734, 247, "Peak E           " + std::to_string(amplitude) + " V/m");
        canvas.label(734, 282, "Mean flux     " + number(wave.meanIntensity()) + " W/m^2");
        canvas.label(734, 345, "PROBE AT 1.5 m", 16, gold);
        canvas.label(734, 380, "Ey     " + number(wave.electric(1.5, time)) + " V/m");
        canvas.label(734, 415, "Bz     " + number(wave.magnetic(1.5, time) * 1e9) + " nT");
        canvas.label(734, 485, "1 second shows 1 ns", 16);
    }
};
int main() {
    return run<Maxwell>(study::maxwell, "Maxwell waves",
                        "Left / Right   frequency     Up / Down   peak E     D   reverse");
}
