#include "Lab.hpp"
#include "modern/SternGerlach.hpp"
#include <array>
#include <cstdint>
#include <random>

namespace {
using namespace lab;
using namespace majorana::modern;
using std::numbers::pi;

struct SternGerlach {
    static constexpr std::array modes{SpinFilter::Both, SpinFilter::Plus, SpinFilter::Minus,
                                      SpinFilter::Bypass};
    static constexpr std::array rates{6, 60, 600};
    static constexpr std::array names{"Both paths", "Keep +n", "Keep −n", "Bypass n"};
    int angle = 90, mode = 0, speed = 1;
    double carry = 0;
    std::mt19937 engine{1922};
    std::array<std::uint64_t, 3> counts{};
    std::array<int, 52> recent{};
    std::uint64_t total = 0;

    void clear() {
        carry = 0;
        counts.fill(0);
        total = 0;
    }

    void preset(int i) {
        *this = SternGerlach{};
        angle = i * 90;
    }

    void key(sf::Keyboard::Key k) {
        using K = sf::Keyboard;
        const int dx = (k == K::Right) - (k == K::Left);
        const int dy = (k == K::Up) - (k == K::Down);
        speed = std::clamp(speed + dy, 0, 2);
        if (k == K::M)
            mode = (mode + 1) % modes.size();
        const int next = std::clamp(angle + 5 * dx, 0, 180);
        if (angle != next || k == K::M || k == K::C)
            clear();
        angle = next;
    }

    void paths(Canvas& c, double theta) const {
        const auto filter = modes[mode];
        const double p = spinOverlap(theta);
        c.label(34, 96, "Input", 16, mint);
        c.label(162, 96, "Axis n", 16);
        c.label(293, 96, "Measured paths", 16);
        c.label(489, 96, "Final z", 16);
        c.label(34, 200, "+z", 20, mint);
        auto analyser = [&](Point centre) {
            c.box(centre - Point(21, 21), {42, 42}, ui::dataPanel);
            c.label(centre.x - 6, centre.y - 13, "z", 19, Color::White);
        };
        auto detector = [&](float y, double weight, double up) {
            Point centre{518, y};
            for (int sign : {1, -1}) {
                const bool on = weight * (sign == 1 ? up : 1 - up) > 0;
                Color color = on ? (sign == 1 ? mint : gold) : ui::border;
                const Point end{604, y - sign * 27};
                c.line(centre, end, color);
                c.dot(end, 5, color);
                c.label(620, end.y - 10, sign == 1 ? "+z" : "−z", 15, on ? color : muted);
            }
            analyser(centre);
        };
        if (filter == SpinFilter::Bypass) {
            c.line({83, 213}, {518, 213}, mint);
            c.label(183, 166, "No intermediate measurement", 17, mint);
            detector(213, 1, 1);
            return;
        }

        const Point magnet{190, 213};
        c.line({83, 213}, magnet, mint);
        for (int sign : {1, -1}) {
            float y = 213 - sign * 54;
            double weight = sign == 1 ? p : 1 - p;
            bool blocked = filter == (sign == 1 ? SpinFilter::Minus : SpinFilter::Plus);
            const Color beam = weight > 0 ? Color::White : ui::border;
            c.line(magnet, {283, y}, beam);
            c.line({283, y}, {421, y}, beam);
            c.line({421, y}, {518, y}, blocked ? ui::border : beam);
            c.label(287, y + (sign == 1 ? 9 : -29),
                    std::string(sign == 1 ? "+n    " : "−n    ") + number(100 * weight, 1) + "%",
                    15, muted);
            if (blocked)
                c.box({418, y - 15}, {6, 30}, gold);
            detector(y, blocked ? 0 : weight, weight);
        }
        c.dot(magnet, 39, ui::dataPanel);
        c.ring(magnet, 39, ui::border);
        c.line(magnet, magnet - Point(0, 31), muted);
        Point axis{float(29 * std::sin(theta)), float(-29 * std::cos(theta))};
        c.line(magnet - axis, magnet + axis, gold);
        c.dot(magnet + axis, 4, gold);
    }

    void draw(Canvas& c, double dt) {
        const double theta = angle / 180. * pi;
        const SpinOutcomes prediction = sternGerlach(theta, modes[mode]);
        std::discrete_distribution<int> outcome{prediction.positive, prediction.negative,
                                                prediction.blocked};
        carry += dt * rates[speed];
        while (carry >= 1) {
            carry -= 1;
            const int channel = outcome(engine);
            ++counts[channel];
            recent[total % recent.size()] = channel;
            ++total;
        }
        paths(c, theta);
        const std::array colors{mint, gold, muted};
        const std::array channels{"+z", "−z", "Blocked"};
        const std::array expected{prediction.positive, prediction.negative, prediction.blocked};
        c.label(34, 324, "Sample fractions    /    white ticks mark predictions", 16, mint);
        for (int i = 0; i < 3; ++i) {
            float y = 369 + 38 * i;
            const double fraction = total ? double(counts[i]) / total : 0;
            c.label(34, y - 12, channels[i], 16, colors[i]);
            c.box({130, y - 6}, {410, 12}, ui::dataPanel);
            c.box({130, y - 6}, {float(410 * fraction), 12}, colors[i]);
            c.box({float(129 + 410 * expected[i]), y - 10}, {2, 20}, Color::White);
            c.label(574, y - 12, total ? number(100 * fraction, 1) + " %" : "—", 16);
        }
        c.label(34, 478, "Recent outcomes    /    newest on the right", 15);
        for (std::size_t i = 0; i < recent.size(); ++i) {
            const auto color =
                i < total ? colors[recent[(total - 1 - i) % recent.size()]] : ui::dataPanel;
            c.box({646 - 12.f * i, 511}, {9, 20}, color);
        }
        c.showDetails();
        c.label(734, 122, names[mode], 22, mint);
        c.label(734, 173, "Axis tilt θ     " + std::to_string(angle) + "°");
        c.label(734, 207, "Rate             " + std::to_string(rates[speed]) + " atoms/s");
        c.label(734, 248, "PREPARED    /    " + std::to_string(total), 16, gold);
        for (int i = 0; i < 3; ++i) {
            c.label(734, 286 + 32 * i, channels[i], 16, colors[i]);
            c.label(860, 286 + 32 * i, std::to_string(counts[i]), 17, Color::White);
        }
        c.label(734, 408, "PREDICTED    /    PER INPUT", 15, mint);
        c.label(734, 445, "P(+z)    " + number(100 * prediction.positive, 2) + " %");
        c.label(734, 481, "P(−z)    " + number(100 * prediction.negative, 2) + " %");
        if (modes[mode] == SpinFilter::Bypass)
            c.formula("No n measurement", "P(+z) = 1     P(−z) = 0");
        else
            c.formula("p = cos²(θ/2)     q = 1 − p",
                      "p = " + number(spinOverlap(theta), 4) +
                          "     P(−z) = " + (modes[mode] == SpinFilter::Both ? "2pq" : "pq") +
                          " = " + number(prediction.negative, 4));
    }
};
} // namespace

int run_stern_gerlach_demo(sf::RenderWindow& window, std::string_view topic) {
    return lab::run<SternGerlach>(
        window, topic, majorana::study::sternGerlach, "Stern–Gerlach experiment",
        "← →   Tilt     M   Filter / bypass     ↑ ↓   Rate     C   Clear counts");
}
