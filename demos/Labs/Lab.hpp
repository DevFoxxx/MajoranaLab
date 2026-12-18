#pragma once
#include "../GuideView.hpp"
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>
namespace lab {
using Point = sf::Vector2f;
using Color = sf::Color;
const Color mint(78, 225, 199), gold(255, 190, 92), ink(15, 24, 43), muted(154, 178, 205),
    blue(57, 115, 211);
inline std::string number(double x, int decimals = 2) {
    if (x == 0)
        x = 0; // Avoid negative zero in static force readouts.
    std::ostringstream s;
    s << std::fixed << std::setprecision(decimals) << x;
    return s.str();
}
struct Canvas {
    sf::RenderWindow& window;
    sf::Font font;
    explicit Canvas(sf::RenderWindow& target) : window(target) { ui::loadFont(font); }
    sf::FloatRect details, equations;
    void begin(const std::string& title, const std::string& keys, bool reposition) {
        float w = std::max(1u, window.getSize().x),
              h = std::max(1.f, window.getSize().y - ui::barHeight(window));
        bool narrow = w < 1.17f * h;
        float head = std::min(h * .085f, 64.f);
        float foot = std::min(h * .073f, 50.f);
        float strip = std::min(h * (narrow ? .10f : .085f), narrow ? 86.f : 62.f);
        float middle = h - head - foot - strip;
        sf::FloatRect scene = narrow ? sf::FloatRect(0, head, w, middle * .50f)
                                     : sf::FloatRect(0, head, w * .63f, middle);
        details = narrow ? sf::FloatRect(0, head + scene.height, w, middle - scene.height)
                         : sf::FloatRect(scene.width, head, w - scene.width, middle);
        equations = {0, h - foot - strip, w, strip};
        window.clear(ink);
        ui::fit(window, {0, 0, w, head}, {0, 0, w, head});
        box({0, 0}, {w, head}, Color(20, 33, 54));
        fitted("MAJORANALAB", w * .025f, head * .27f, w * .21f, 19, mint);
        fitted(title, w * .26f, head * .22f, w * .56f, 23, Color::White);
        fitted("F11   Fullscreen", w * .845f, head * .32f, w * .14f, 14, muted);
        ui::fit(window, {0, 0, w, foot}, {0, h - foot, w, foot});
        fitted(keys, w * .025f, foot * .23f, w * .73f, 17, gold);
        fitted(reposition ? "Space   Origin    R   Reset" : "Space   Pause     R   Reset", w * .78f,
               foot * .26f, w * .20f, 15, muted);
        ui::fit(window, {0, 82, 700, 480}, scene);
    }
    void fitted(const std::string& value, float x, float y, float width, unsigned size,
                Color color) {
        ui::fittedText(window, font, value, x, y, width, size, color);
    }
    void formula(const std::string& symbolic, const std::string& numeric) {
        const auto previous = window.getView();
        const float w = equations.width, h = equations.height;
        ui::fit(window, {0, 0, w, h}, equations);
        box({0, 0}, {w, h}, Color(20, 36, 55));
        box({0, 0}, {4, h}, mint);
        if (h > w * .078f) {
            fitted(symbolic, w * .025f, h * .08f, w * .95f, 17, mint);
            fitted(numeric, w * .025f, h * .53f, w * .95f, 17, Color::White);
        } else {
            fitted(symbolic, w * .025f, h * .27f, w * .44f, 18, mint);
            fitted(numeric, w * .49f, h * .27f, w * .49f, 18, Color::White);
        }
        window.setView(previous);
    }
    void showDetails() {
        ui::fit(window, {698, 90, 380, 464}, details);
        box({710, 102}, {356, 440}, Color(24, 38, 63));
        box({710, 102}, {4, 440}, mint);
    }
    void label(float x, float y, std::string value, unsigned size = 17, Color color = muted) {
        float limit = x >= 710 ? 1055 : 695;
        fitted(value, x, y, std::max(1.f, limit - x), size, color);
    }
    void line(Point a, Point b, Color color = muted) {
        sf::Vertex v[] = {{a, color}, {b, color}};
        window.draw(v, 2, sf::Lines);
    }
    void ring(Point p, float r, Color color) {
        sf::CircleShape circle(r, 120);
        circle.setPosition(p.x - r, p.y - r);
        circle.setFillColor(Color::Transparent);
        circle.setOutlineColor(color);
        circle.setOutlineThickness(1.f);
        window.draw(circle);
    }
    void dot(Point p, float r, Color color) {
        sf::CircleShape c(r);
        c.setOrigin(r, r);
        c.setPosition(p);
        c.setFillColor(color);
        window.draw(c);
    }
    void box(Point p, Point size, Color color) {
        sf::RectangleShape b(size);
        b.setPosition(p);
        b.setFillColor(color);
        window.draw(b);
    }
};
template <class Model>
int run(sf::RenderWindow& window, std::string_view topic, const majorana::study::Guide& guide,
        std::string title, std::string keys) {
    Canvas canvas(window);
    ui::Fullscreen fullscreen;
    ui::Playback playback;
    Model model;
    constexpr bool reposition = requires { model.reposition(); };
    auto initialMode = [&] {
        if constexpr (requires { model.topic(topic); })
            model.topic(topic);
    };
    initialMode();
    bool showGuide = false;
    sf::Clock clock;
    while (window.isOpen()) {
        sf::Event e;
        while (window.pollEvent(e)) {
            if (e.type == sf::Event::Closed) {
                window.close();
                return 0;
            }
            if (e.type != sf::Event::KeyPressed)
                continue;
            auto k = e.key.code;
            if (k == sf::Keyboard::Escape)
                return 0;
            if (k == sf::Keyboard::F1) {
                showGuide = !showGuide;
                clock.restart();
                continue;
            }
            if (showGuide)
                continue;
            if constexpr (reposition) {
                if (k == sf::Keyboard::Space) {
                    model.reposition();
                    continue;
                }
            }
            if (k == sf::Keyboard::F11) {
                fullscreen.toggle(window, "MajoranaLab / " + title);
                clock.restart();
            } else if (k == sf::Keyboard::R) {
                model = Model{};
                initialMode();
                playback = {};
                clock.restart();
            } else if (!playback.handle(k == sf::Keyboard::Space ? sf::Keyboard::P : k,
                                        [&](int i) { model.preset(i); })) {
                if constexpr (requires { model.key(e.key); })
                    model.key(e.key);
                else
                    model.key(k);
            }
        }
        if (showGuide) {
            if constexpr (requires { model.guide(); })
                ui::drawGuide(window, canvas.font, model.guide());
            else
                ui::drawGuide(window, canvas.font, guide);
            continue;
        }
        double dt = playback.tick(clock);
        canvas.begin(title, keys, reposition);
        model.draw(canvas, dt);
        playback.bar(window, canvas.font, !topic.empty());
        window.display();
    }
    return 0;
}
} // namespace lab
