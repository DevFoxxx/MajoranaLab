#include "Lab.hpp"
#include "electromagnetism/YeeWave.hpp"
#include <deque>
using namespace lab;
using namespace majorana;

struct Maxwell {
    int mhz = 300, amplitude = 60, direction = 1, cells = 24, probeCm = 150;
    bool trace = false;
    em::PlaneWave wave{double(amplitude), mhz * 1e6, direction};
    em::YeeWave grid{wave, cells};
    std::vector<double> previous = grid.electric();
    std::deque<double> history;
    double time = 0, gridTime = 0;

    void restart() {
        wave = em::PlaneWave(amplitude, mhz * 1e6, direction);
        grid = em::YeeWave(wave, cells);
        previous = grid.electric();
        history.clear();
        time = gridTime = 0;
    }
    void preset(int index) {
        *this = Maxwell{};
        if (index == 1) {
            cells = 8;
            mhz = 600;
        }
        if (index == 2) {
            direction = -1;
            amplitude = 30;
            cells = 48;
            trace = true;
        }
        restart();
    }
    void key(sf::Keyboard::Key k) {
        if (k == sf::Keyboard::T) {
            trace = !trace;
            return;
        }
        if (k == sf::Keyboard::D)
            direction = -direction;
        else if (k == sf::Keyboard::N)
            cells = cells == 8 ? 24 : cells == 24 ? 48 : 8;
        else if (k == sf::Keyboard::X)
            probeCm = (probeCm + 25) % 325;
        else if (k == sf::Keyboard::Up)
            amplitude = std::min(100, amplitude + 5);
        else if (k == sf::Keyboard::Down)
            amplitude = std::max(5, amplitude - 5);
        else if (k == sf::Keyboard::Right)
            mhz = std::min(600, mhz + 25);
        else if (k == sf::Keyboard::Left)
            mhz = std::max(100, mhz - 25);
        else
            return;
        restart();
    }

    // Interpolate periodic samples for display, keeping the solver on its CFL step.
    double sample(const std::vector<double>& values, double x) const {
        double position = x / grid.spacing();
        int i = int(position) % cells;
        return std::lerp(values[i], values[(i + 1) % cells], position - std::floor(position));
    }
    void draw(Canvas& canvas, double dt) {
        time += dt * 1e-9;
        double probe = probeCm / 100.;
        while (gridTime < time) {
            previous = grid.electric();
            history.push_back(sample(previous, probe));
            if (history.size() > std::size_t(4 * cells + 1))
                history.pop_front();
            grid.step();
            gridTime += grid.stepTime();
        }
        double fraction = std::clamp(1 + (time - gridTime) / grid.stepTime(), 0., 1.);
        auto current = [&](double x) {
            return std::lerp(sample(previous, x), sample(grid.electric(), x), fraction);
        };
        // At fixed Courant number 1/2 there are 2N time steps per period.
        double span = 2 / wave.frequency;
        double start = std::max(0., time - span);
        canvas.label(36, 96, "Ey  /  V/m     exact", 16, mint);
        canvas.label(302, 96, "Yee samples", 16, sf::Color::White);
        canvas.label(36, 300, "Bz  /  nT     exact", 16, gold);
        canvas.label(495, 96, trace ? "Probe vs time" : "Spatial profile", 15);
        for (int i = 0; i <= 6; ++i) {
            float x = 48 + 100 * i;
            canvas.line({x, 126}, {x, 486}, Color(40, 60, 88));
            canvas.label(x - 12, 500,
                         trace ? number((start + span * i / 6) * 1e9, 1) : number(i / 2., 1), 14);
        }
        canvas.label(322, 529, trace ? "t  /  ns" : "x  /  m", 15);
        for (bool magnetic : {false, true}) {
            float axis = magnetic ? 407 : 206;
            canvas.line({48, axis}, {648, axis});
            auto point = [&](int i) {
                double x = trace ? probe : i / 200., t = trace ? start + span * i / 600 : time;
                double value = magnetic ? wave.magnetic(x, t) * em::c : wave.electric(x, t);
                return Point(48 + i, axis - .75 * value);
            };
            int count = trace ? int(std::clamp(600 * (time - start) / span, 0., 600.)) : 600;
            for (int i = 1; i <= count; ++i)
                canvas.line(point(i - 1), point(i), magnetic ? gold : mint);
            canvas.dot(point(trace ? count : probeCm * 2), 5, sf::Color::White);
        }
        if (trace) {
            double t = gridTime - history.size() * grid.stepTime();
            for (double value : history) {
                if (t >= start && t <= time)
                    canvas.dot({float(48 + 600 * (t - start) / span), float(206 - .75 * value)}, 2,
                               sf::Color::White);
                t += grid.stepTime();
            }
        } else {
            for (int i = 0; i * grid.spacing() <= 3; ++i) {
                double x = i * grid.spacing();
                canvas.dot({float(48 + x * 200), float(206 - .75 * current(x))}, 2,
                           sf::Color::White);
            }
        }
        double exact = wave.electric(probe, time);
        canvas.showDetails();
        canvas.label(734, 120, direction > 0 ? "Wave toward +x" : "Wave toward -x", 22, mint);
        canvas.label(734, 165, "Frequency   " + std::to_string(mhz) + " MHz");
        canvas.label(734, 197, "Wavelength  " + number(wave.wavelength(), 3) + " m");
        canvas.label(734, 229, "Peak E           " + std::to_string(amplitude) + " V/m");
        canvas.label(734, 261, "Mean flux     " + number(wave.meanIntensity(), 3) + " W/m^2");
        canvas.label(734, 310, "PROBE    " + number(probe) + " m     " + number(time * 1e9) + " ns",
                     15, gold);
        canvas.label(734, 345, "Ey      " + number(exact) + " V/m");
        canvas.label(734, 375, "Bz      " + number(wave.magnetic(probe, time) * 1e9) + " nT");
        canvas.label(734, 418, "Yee    " + std::to_string(cells) + " cells / wavelength", 15, mint);
        canvas.label(734, 451, "Step   " + number(grid.stepTime() * 1e12, 2) + " ps");
        canvas.label(734, 487, "1x playback     1 ns per s", 15);
        canvas.formula("c = f lambda     |     c dt / dx = 0.5",
                       "Ey (Yee) = " + number(current(probe)) + " V/m    |    error = " +
                           number(std::abs(current(probe) - exact), 3) + " V/m");
    }
};
int run_maxwell_demo(sf::RenderWindow& window, std::string_view topic) {
    return lab::run<Maxwell>(window, topic, study::maxwell, "Maxwell waves",
                             "L/R freq  Up/Dn E  D reverse  N grid  T trace  X probe");
}
