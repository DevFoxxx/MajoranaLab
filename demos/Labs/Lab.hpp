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
    std::ostringstream s;
    s << std::fixed << std::setprecision(decimals) << x;
    return s.str();
}
struct Canvas {
    sf::RenderWindow window;
    sf::Font font;
    explicit Canvas(std::string title)
        : window(sf::VideoMode(1100, 650), "MajoranaLab / " + title, sf::Style::Default) {
        window.setFramerateLimit(60);
        if (!font.loadFromFile("assets/fonts/DejaVuSans-Bold.ttf"))
            throw std::runtime_error("Run from build or repository root");
    }
    sf::FloatRect details;
    void begin(const std::string &title, const std::string &keys, bool paused) {
        float w = std::max(1u, window.getSize().x), h = std::max(1u, window.getSize().y);
        bool narrow = w < 1.24f * h;
        float head = std::min(h * .12f, w * .12f);
        float foot = std::min(h * .15f, w * .16f);
        float middle = h - head - foot;
        sf::FloatRect scene = narrow ? sf::FloatRect(0, head, w, middle * .5f)
                                     : sf::FloatRect(0, head, w * .63f, middle);
        details = narrow ? sf::FloatRect(0, head + scene.height, w, middle - scene.height)
                         : sf::FloatRect(scene.width, head, w - scene.width, middle);
        window.clear(ink);
        ui::fit(window, {0, 0, 700, 72}, {0, 0, w, head});
        label(18, 16, "MAJORANA   /   " + title, 24, mint);
        ui::fit(window, {0, 0, 650, 80}, {0, h - foot, w, foot});
        line({10, 1}, {640, 1});
        label(15, 10, keys, 17, gold);
        label(15, 43,
              paused ? "SPACE  resume    R  reset    Esc  exit    F1  guide"
                     : "SPACE  pause    R  reset    Esc  exit    F1  guide",
              16);
        ui::fit(window, {0, 82, 700, 480}, scene);
    }
    void showDetails() {
        ui::fit(window, {698, 90, 380, 464}, details);
        box({710, 102}, {356, 440}, Color(24, 38, 63));
        box({710, 102}, {4, 440}, mint);
    }
    void label(float x, float y, std::string value, unsigned size = 17, Color color = muted) {
        sf::Text t(value, font, size);
        t.setPosition(x, y);
        t.setFillColor(color);
        window.draw(t);
    }
    void line(Point a, Point b, Color color = muted) {
        sf::Vertex v[] = {{a, color}, {b, color}};
        window.draw(v, 2, sf::Lines);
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
int run(const majorana::study::Guide &guide, std::string title, std::string keys) {
    Canvas c(title);
    Model model;
    bool paused = false, showGuide = false;
    sf::Clock clock;
    while (c.window.isOpen()) {
        sf::Event e;
        while (c.window.pollEvent(e)) {
            if (e.type == sf::Event::Closed)
                return 0;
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
            if (k == sf::Keyboard::Space)
                paused = !paused;
            else if (k == sf::Keyboard::R) {
                model = Model{};
                paused = false;
            } else
                model.key(k);
        }
        if (showGuide) {
            ui::drawGuide(c.window, c.font, guide);
            continue;
        }
        double dt = std::min(0.05f, clock.restart().asSeconds());
        c.begin(title, keys, paused);
        model.draw(c, paused ? 0 : dt);
        c.window.display();
    }
    return 0;
}
} // namespace lab
