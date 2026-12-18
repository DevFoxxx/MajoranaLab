#pragma once
#include "Layout.hpp"
#include <array>
#include <filesystem>
#include <stdexcept>
#include <string_view>

namespace ui {
inline void loadFont(sf::Font& font, const char* name = "DejaVuSans-Bold.ttf") {
    namespace fs = std::filesystem;
    std::error_code error;
    auto dir = fs::read_symlink("/proc/self/exe", error).parent_path();
    // Entry points live at different depths inside the same build tree.
    for (int level = 0; level < 4 && !dir.empty(); ++level, dir = dir.parent_path()) {
        auto path = dir / "assets" / "fonts" / name;
        if (fs::is_regular_file(path) && font.loadFromFile(path.string()))
            return;
    }
    if (!font.loadFromFile((fs::path("assets/fonts") / name).string()))
        throw std::runtime_error(std::string("Missing font: ") + name);
}

inline void fittedText(sf::RenderWindow& window, const sf::Font& font, const std::string& value,
                       float x, float y, float width, unsigned size, sf::Color color) {
    sf::Text text(utf8(value), font, size);
    text.setFillColor(color);
    auto bounds = text.getLocalBounds();
    float scale = std::min(1.f, width / std::max(1.f, bounds.left + bounds.width));
    text.setScale(scale, scale);
    text.setPosition(x, y + size * (1 - scale) * .5f);
    window.draw(text);
}

struct Playback {
    bool paused = false;
    bool stepping = false;
    int selected = -1;
    int rate = 2;
    static constexpr std::array<float, 5> speeds = {.25f, .5f, 1.f, 1.5f, 2.f};
    static constexpr std::array<const char*, 5> labels = {"0.25×", "0.5×", "1×", "1.5×", "2×"};
    // Playback seconds, before the experiment's conversion to physical time.
    float advance(float elapsed) {
        if (stepping) {
            stepping = false;
            return 1.f / 60;
        }
        return paused ? 0.f : std::clamp(elapsed, 0.f, .05f) * speeds[rate];
    }
    float tick(sf::Clock& clock) { return advance(clock.restart().asSeconds()); }

    template <class Preset> bool handle(sf::Keyboard::Key key, Preset preset) {
        using K = sf::Keyboard;
        switch (key) {
        case K::P:
            paused = !paused;
            stepping = false;
            break;
        case K::Period:
            paused = true;
            stepping = true;
            break;
        case K::LBracket:
            rate = std::max(0, rate - 1);
            break;
        case K::RBracket:
            rate = std::min(int(speeds.size()) - 1, rate + 1);
            break;
        case K::F2:
            selected = (selected + 1) % 3;
            preset(selected);
            stepping = false;
            break;
        default:
            return false;
        }
        return true;
    }

    void bar(sf::RenderWindow& window, const sf::Font& font, bool integrated) const {
        auto size = window.getSize();
        const float h = barHeight(window);
        const float w = std::max(1u, size.x);
        fit(window, {0, 0, w, h}, {0, float(size.y) - h, w, h});
        sf::RectangleShape bg({w, h});
        bg.setFillColor({23, 37, 59});
        window.draw(bg);
        const std::string speed = labels[rate];
        const std::string preset = selected >= 0 ? "  " + std::to_string(selected + 1) + "/3" : "";
        const std::string status = paused ? "P   Resume" : "P   Pause";
        const std::string exit = integrated ? "Esc   Theory" : "Esc   Exit";
        const sf::Color accent(78, 225, 199), text(203, 218, 237), yellow(255, 195, 98);
        float y = (h - 20) / 2;
        fittedText(window, font, status, w * .02f, y, w * .14f, 15, paused ? yellow : accent);
        fittedText(window, font, ".   Step", w * .18f, y, w * .10f, 15, text);
        fittedText(window, font, "[  ]   Speed  " + speed, w * .29f, y, w * .18f, 15, accent);
        fittedText(window, font, "F2   Preset" + preset, w * .49f, y, w * .17f, 15, text);
        fittedText(window, font, "F1   Guide", w * .69f, y, w * .12f, 15, text);
        fittedText(window, font, exit, w * .855f, y, w * .13f, 15, yellow);
    }
};
} // namespace ui
