#pragma once
#include <SFML/Graphics.hpp>
#include <algorithm>

namespace ui {
inline const sf::Color background(15, 24, 43), controlPanel(20, 33, 54), dataPanel(24, 38, 63),
    border(61, 89, 123), accent(78, 225, 199), secondary(173, 193, 215), gold(255, 190, 92);

inline sf::String utf8(const std::string& text) {
    return sf::String::fromUtf8(text.begin(), text.end());
}

// Fit logical coordinates inside a pixel rectangle. Each view clips its own
// draw calls, so even long vectors and trails cannot reach adjacent panels.
inline void fit(sf::RenderWindow& window, sf::FloatRect source, sf::FloatRect slot) {
    auto size = window.getSize();
    if (!size.x || !size.y)
        return;
    float scale = std::min(slot.width / source.width, slot.height / source.height);
    float w = source.width * scale, h = source.height * scale;
    sf::View view(source);
    view.setViewport({(slot.left + (slot.width - w) / 2) / size.x,
                      (slot.top + (slot.height - h) / 2) / size.y, w / size.x, h / size.y});
    window.setView(view);
}

inline float barHeight(const sf::RenderWindow& window) {
    return std::min(44.f, window.getSize().y * .075f);
}

struct Layout {
    sf::RenderWindow& window;
    sf::FloatRect scene, controls, details;

    Layout(sf::RenderWindow& target, sf::FloatRect world, sf::Vector2f left, sf::Vector2f right)
        : window(target) {
        float w = std::max(1u, target.getSize().x);
        float h = std::max(1.f, target.getSize().y - barHeight(window));
        float split = left.x / (left.x + right.x);
        if (w < 1.20f * h) {
            float top = std::clamp(w * world.height / world.width, h * .35f, h * .55f);
            scene = {0, 0, w, top};
            controls = {0, top, w * split, h - top};
            details = {w * split, top, w * (1 - split), h - top};
        } else {
            float sides = std::min(w * .58f, h * (left.x + right.x) / std::max(left.y, right.y));
            controls = {0, 0, sides * split, h};
            scene = {controls.width, 0, w - sides, h};
            details = {controls.width + scene.width, 0, sides - controls.width, h};
        }
        fit(window, world, scene);
        hud = {0, 0, left.x, left.y};
        analytics = {0, 0, right.x, right.y};
    }
    void showControls() const { fit(window, hud, controls); }
    void showDetails() const { fit(window, analytics, details); }

  private:
    sf::FloatRect hud, analytics;
};

struct Fullscreen {
    sf::RenderWindow* owner = nullptr;
    bool active = false;
    // Leaving an experiment also restores the reader's windowed geometry.
    ~Fullscreen() {
        if (active && owner->isOpen())
            toggle(*owner, "MajoranaLab");
    }

    sf::Vector2u previous;
    void toggle(sf::RenderWindow& window, const sf::String& title) {
        owner = &window;
        if (!active)
            previous = window.getSize();
        active = !active;
        window.create(active ? sf::VideoMode::getDesktopMode()
                             : sf::VideoMode(previous.x, previous.y),
                      title, active ? sf::Style::Fullscreen : sf::Style::Default);
        window.setFramerateLimit(60);
    }
};
} // namespace ui
