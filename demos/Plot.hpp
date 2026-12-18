#pragma once
#include "Layout.hpp"
#include <cmath>
#include <iomanip>
#include <initializer_list>
#include <limits>
#include <span>
#include <sstream>

namespace ui {
struct Series {
    std::span<const sf::Vector2f> points;
    sf::Color color;
};

// Map physical coordinates to a common scale. Nonfinite samples break the line.
inline void plot(sf::RenderWindow& window, const sf::Font& font, sf::FloatRect screen,
                 const std::string& title, const std::string& xUnit, const std::string& yUnit,
                 std::initializer_list<Series> curves) {
    double x0 = std::numeric_limits<double>::infinity(), y0 = x0;
    double x1 = -x0, y1 = -x0;
    auto valid = [](sf::Vector2f p) { return std::isfinite(p.x) && std::isfinite(p.y); };
    for (const auto& curve : curves) {
        for (auto p : curve.points) {
            if (!valid(p))
                continue;
            x0 = std::min(x0, double(p.x));
            x1 = std::max(x1, double(p.x));
            y0 = std::min(y0, double(p.y));
            y1 = std::max(y1, double(p.y));
        }
    }

    const float left = screen.left + 67, right = screen.left + screen.width - 12;
    const float top = screen.top + 34, bottom = screen.top + screen.height - 26;
    if (left >= right || top >= bottom)
        return;
    sf::RectangleShape bg({screen.width, screen.height});
    bg.setPosition(screen.left, screen.top);
    bg.setFillColor({15, 19, 32});
    bg.setOutlineThickness(1);
    bg.setOutlineColor({64, 86, 122});
    window.draw(bg);

    auto label = [&](const std::string& value, float x, float y, float width,
                     sf::Color color = {185, 203, 228}) {
        sf::Text text(utf8(value), font, 12);
        if (float w = text.getLocalBounds().width; w > width)
            text.setScale(width / w, width / w);
        text.setFillColor(color);
        text.setPosition(x, y);
        window.draw(text);
    };
    label(title, screen.left + 8, screen.top + 5, screen.width - 16, {103, 210, 248});
    if (x0 > x1)
        return;
    auto expand = [](double& lo, double& hi) {
        if (lo == hi) {
            double padding = lo == 0 ? 1 : std::abs(lo) * 0.1;
            lo -= padding;
            hi += padding;
        }
    };
    expand(x0, x1);
    expand(y0, y1);
    auto sx = [&](double x) { return float(left + (x - x0) * (right - left) / (x1 - x0)); };
    auto sy = [&](double y) { return float(bottom - (y - y0) * (bottom - top) / (y1 - y0)); };
    auto number = [](double value) {
        std::ostringstream s;
        s << std::setprecision(4) << value;
        return s.str();
    };
    label(number(y1), screen.left + 5, top - 8, 58);
    label(number(y0), screen.left + 5, bottom - 8, 58);
    label(yUnit, screen.left + 5, (top + bottom) / 2 - 8, 58);
    label(number(x0), left - 12, bottom + 5, 50);
    label(number(x1), right - 45, bottom + 5, 52);
    label(xUnit, (left + right) / 2 - 20, bottom + 5, right - left - 90);
    for (float x : {left, right, sx(std::clamp(0., x0, x1))}) {
        sf::Vertex l[] = {{{x, top}, {55, 74, 102}}, {{x, bottom}, {55, 74, 102}}};
        window.draw(l, 2, sf::Lines);
    }
    for (float y : {top, bottom, sy(std::clamp(0., y0, y1))}) {
        sf::Vertex l[] = {{{left, y}, {55, 74, 102}}, {{right, y}, {55, 74, 102}}};
        window.draw(l, 2, sf::Lines);
    }
    for (const auto& curve : curves) {
        sf::VertexArray line(sf::LineStrip);
        for (auto p : curve.points) {
            if (!valid(p)) {
                if (line.getVertexCount())
                    window.draw(line);
                line.clear();
                continue;
            }
            line.append({{sx(p.x), sy(p.y)}, curve.color});
        }
        if (line.getVertexCount()) {
            window.draw(line);
            sf::CircleShape end(3);
            end.setOrigin(3, 3);
            end.setPosition(line[line.getVertexCount() - 1].position);
            end.setFillColor(curve.color);
            window.draw(end);
        }
    }
}
} // namespace ui
